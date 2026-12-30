#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "havok_base.h"

#include "hknpCollisionTypes.h"
#include "shared/hknpCollisionQueryContext.h"
#include "types/hknpBodyIdPair.h"
#include "types/hknpCompositeShape.h"
#include "types/hknpShapeKeyMask.h"

extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint;  // 1/2047, 1/2047, 1/1023
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort;  // 1/31, 1/31, 1/63
extern const int hknpCompressedMeshShapeInternals_s_customPrimitiveToShapeType[];       // shape type of each custom primitive kind
extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];  // used-bits mask per shape key path size
extern const char str_P_P4_Other_DevRel_Clients_Bethesda_Insti[];      // source file name of the static mesh tree

namespace hknpCollisionQueryType {
enum Enum { GET_CLOSEST_POINTS = 4 };
}

// The shared shape declaration lacks the nested ScaleMode enum. Pass its integer value.
extern void hknpShapeUtil_calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex *__restrict vertices, int numVertices,
                          int mode, hkVector4f *__restrict scaleInOut, float *__restrict radiusInOut,
                          hkVector4f *__restrict offsetOut);

namespace hkcdGsk {
GetClosestPointStatus getClosestPoint(const hkcdVertex *, int, const hkcdVertex *, int,
                                      const GetClosestPointInput &, Cache *__restrict, GetClosestPointOutput &);
} // namespace hkcdGsk

struct hknpQueryFilterData {
    __forceinline hknpQueryFilterData() {
        m_materialId = hknpMaterialId(0xffff);
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
};
// Q14: Force the query constructors, decoder and scale helpers inline to keep the original call list.
struct hknpCollisionResult {
    struct BodyInfo {
        __forceinline void reset() {
            m_bodyId = hknpBodyId(0x7fffffff);
            m_shapeKey = 0xffffffff;
            m_shapeMaterialId = hknpMaterialId(0xffff);
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
        __forceinline BodyInfo() {}
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned> m_shapeKey;
        hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUlong> m_shapeUserData;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<unsigned> m_hitResult;
    __forceinline explicit hknpCollisionResult(hknpCollisionQueryType::Enum type) {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
        m_queryType = type;
        m_hitResult = 0;
    }
};
class hknpCollisionQueryCollector : public hkBaseObject {
  public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult &hit);
    __forceinline const hkSimdFloat32 &getEarlyOutThreshold() const { return m_earlyOutThreshold; }
    unsigned m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpShapeKeyPath {
    unsigned getKey() const { return m_key; }
    __forceinline void appendSubKey(unsigned subKey, int numBits) {
        // Q14: Keep the new path length as int and index the mask with the old length.
        const int newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }
    unsigned m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};
struct hknpShapeQueryInfo {
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo &other) {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }
    hkPadSpu<const hknpBody *> m_body;
    hkPadSpu<const hknpShape *> m_rootShape;
    hkPadSpu<const hknpShape *> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf *> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned> m_shapeIsScaled;
    hkPadSpu<unsigned> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};
class hknpCollisionFilter : public hkReferencedObject {
  public:
    struct FilterInput {
        __forceinline FilterInput() {}
        hknpQueryFilterData m_filterData;
        const hknpBody *m_body;
        const hknpShape *m_rootShape;
        const hknpShape *m_parentShape;
        unsigned m_shapeKey;
        const hknpShape *m_shape;
    };
    virtual int filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum type, bool swapped, const FilterInput &a,
                                    const FilterInput &b) const;
};
class hknpShapeTagCodec : public hkReferencedObject {
  public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum, const hknpBody *, const hknpShape *,
                                           hknpQueryFilterData *) const;
    virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum type, const hknpBody *body,
                        const hknpShape *root, const hknpShape *parent, unsigned key, const hknpShape *child,
                        hknpQueryFilterData *data) const;
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter *> m_filter;
    hknpQueryFilterData m_filterData;
};
struct hknpClosestPointsQuery : hknpCollisionQuery {};

// Bit fields of the two packed vertex formats.
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ; // shared vertex, z: 22 bits
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY; // shared vertex, y: 21 bits
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX; // shared vertex, x: 21 bits
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ; // packed vertex, z: 10 bits
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY; // packed vertex, y: 11 bits
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX; // packed vertex, x: 11 bits

namespace hkcdStaticTree {
struct Codec3Axis {
    hkUint8 m_xyz[3];
};
struct Codec3Axis4 : Codec3Axis {
    hkUint8 m_data;
    __forceinline hkBool32 isInternal() const { return m_data & 1; }
    __forceinline int getData() const { return m_data >> 1; }
};
struct Codec3Axis5 {
    hkUint8 m_xyz[3], m_hiData, m_loData;
};
template <class CODEC> struct DynamicStorage {
    typedef CODEC Node;
    hkArray<CODEC> m_nodes;
    __forceinline const Node &getNode(int index) const { return m_nodes[index]; }
};
class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};
template <class STORAGE> class Tree : public STORAGE {
  public:
    hkAabb m_domain;
    __forceinline int findLeafByValue(int value) const {
        // Q14: Save the node count so the scan compares pointer-sized indices.
        for (int i = 0, n = this->m_nodes.getSize(); i < n; ++i) {
            const typename STORAGE::Node &node = this->getNode(i);
            if (!node.isInternal() && value == node.getData())
                return i;
        }
        return -1;
    }
    void getNodeAabb(int node, hkAabb &aabb) const;
};
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
    struct CodecParameters {
        hkVector4f m_offset, m_scale;
    };
    template <class Word, int XBits, int YBits> struct VertexCODEC;
    struct Primitive {
        enum Type { INVALID, TRIANGLE, QUAD, CUSTOM };
        hkUint8 m_indices[4];
        __forceinline Type getType() const {
            const int d = m_indices[3], c = m_indices[2], b = m_indices[1];
            if (d == c) {
                if (c == b)
                    return CUSTOM;
                return TRIANGLE;
            }
            if (m_indices[0] == 0xde && b == 0xad && c == 0xde && d == 0xad)
                return INVALID;
            return QUAD;
        }
    };
    template <class Data> struct PrimitiveDataRunBase {
        Data m_value;
        hkUint8 m_index, m_count;

        const Data &getValue() const { return m_value; }
        int getIndex() const { return m_index; }
        int getCount() const { return m_count; }
    };
    struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> {
        float m_codecParms[6];
        unsigned m_firstPackedVertex;
        struct SharedVertices {
            unsigned m_data;
        } m_sharedVertices;
        struct Primitives {
            unsigned m_data;
        } m_primitives;
        struct DataRuns {
            unsigned m_data;
            __forceinline int getCount() const { return m_data & 255; }
        } m_dataRuns;
        hkUint8 m_numPackedVertices, m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page, m_flags, m_layerData, m_unusedData;
    };
    int m_numPrimitiveKeys, m_bitsPerKey;
};
// VertexCODEC and the two packed widths come from the mesh tree symbols.
// Component, alignBits, place, extract, unpackWide and their local names are ours.
template <class Word, int XBits, int YBits> struct hkcdStaticMeshTreeBase::VertexCODEC {
    enum { ZBits = sizeof(Word) * 8 - XBits - YBits };

    // A component may straddle the two 32-bit words, as Y does for 21/21/22.
    // Move a whole number of bytes first so one lane holds all its bits.
    template <int Start, int Width>
    static __forceinline hkIntVector alignBits(hkIntVectorParameter packed) {
        hkIntVector aligned;
        enum { Shift = Start % 32, ByteShift = (32 - Shift + 7) / 8 };
        if (Shift + Width > 32) {
            aligned.setShiftRight128<ByteShift>(packed);
            aligned.setShiftRight32<(Shift + ByteShift * 8) % 32>(aligned);
        } else if (Shift) {
            aligned.setShiftRight32<Shift>(packed);
        } else {
            aligned = packed;
        }
        return aligned;
    }

    template <int Lane> struct Component {
        enum {
            Start = Lane == 0   ? 0
                    : Lane == 1 ? XBits
                                : XBits + YBits,
            Width = Lane == 0   ? XBits
                    : Lane == 1 ? YBits
                                : ZBits,
            SourceLane = (Start + Width - 1) / 32
        };

        static __forceinline int extract(Word bits) { return (bits >> Start) & ((1u << Width) - 1); }

        // Q14: Split alignment and placement. Pass vectors by reference and return each result by value.
        static __forceinline hkIntVector place(hkIntVectorParameter value, hkIntVectorParameter mask) {
            hkIntVector coordinate;
            if (SourceLane != Lane)
                coordinate.setBroadcast<SourceLane>(value);
            else
                coordinate = value;
            coordinate.setAnd(coordinate, mask);
            return coordinate;
        }

        static __forceinline hkIntVector extract(hkIntVectorParameter packed, hkIntVectorParameter mask) {
            const hkIntVector aligned = alignBits<Start, Width>(packed);
            return place(aligned, mask);
        }
    };

    static __forceinline void unpackWide(const Word &packed, hkIntVector &coordinates) {
        hkIntVector raw;
        // Q14: Name the native word pointer and bind the data masks by reference in Z, Y, X order.
        const hkUint32 *words = reinterpret_cast<const hkUint32 *>(&packed);
        raw.load<sizeof(Word) == 8 ? 2 : 1, HK_IO_NATIVE_ALIGNED>(words);
        const hkIntVector &maskZ = sizeof(Word) == 8 ? hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ : hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ;
        const hkIntVector &maskY = sizeof(Word) == 8 ? hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY : hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY;
        const hkIntVector &maskX = sizeof(Word) == 8 ? hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX : hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX;
        // Q14: Extract X and Y into locals, then combine Z with X and Y in the output.
        const hkIntVector x = Component<0>::extract(raw, maskX);
        const hkIntVector y = Component<1>::extract(raw, maskY);
        coordinates = Component<2>::extract(raw, maskZ);
        coordinates.setOr(coordinates, x);
        coordinates.setOr(coordinates, y);
    }

    static __forceinline void setupParameters(const hkAabb &aabb, CodecParameters &parms) {
        parms.m_offset = aabb.m_min;
        parms.m_scale.setSub(aabb.m_max, aabb.m_min);
        parms.m_scale.mul(sizeof(Word) == 2 ? hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort : hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint);
    }

    static __forceinline void decode(const CodecParameters &params, const Word &packed, hkVector4f &out) {
        hkIntVector coordinates;
        if (sizeof(Word) == 2) {
            // Q14: Extract each scalar component directly from the 16-bit word.
            coordinates.set(Component<0>::extract(packed), Component<1>::extract(packed),
                            Component<2>::extract(packed), 0);
        } else {
            unpackWide(packed, coordinates);
        }
        hkVector4f value;
        coordinates.convertS32ToF32(value);
        out.setAddMul(params.m_offset, params.m_scale, value);
    }
};

template <class Packed, class Shared, int PackedBits, int SharedBits> struct hkcdStaticMeshTreeCommonConfig;
struct hknpCompressedMeshShapeTreeDataRunData {
    hkUint16 m_data;
    __forceinline operator hkUint16() const { return m_data; }
};
struct hknpCompressedMeshShapeTreeDataRun
    : hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData> {};

template <class Config, class Run> struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase {
    typedef VertexCODEC<hkUint64, 21, 21> SharedCodec;
    typedef VertexCODEC<unsigned, 11, 11> PackedCodec;
    typedef VertexCODEC<hkUint16, 5, 5> SmallCodec;
    struct Decoder {
        CodecParameters m_sharedParms, m_packedParms;
        const hkcdStaticMeshTree *m_mesh;
        const Section *m_section;
        const Primitive *m_primitives;
        const unsigned *m_packedVertices;
        const hkUint64 *m_sharedVertices;
        const hkUint16 *m_sharedVerticesIndex;
        const Run *m_primitiveDataRuns;
        int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;

        __forceinline const Primitive &getPrimitive(int localIndex) const { return m_primitives[localIndex]; }
        __forceinline Primitive::Type getPrimitiveType(int localIndex) const {
            return getPrimitive(localIndex).getType();
        }

        __forceinline hknpCompressedMeshShapeTreeDataRunData getPrimitiveData(int localIndex) const {
            // Q14: Read the run pointer after the result and before the bounds.
            const Run *data = 0;
            const Run *runs = m_primitiveDataRuns;
            int searchBounds[2] = {0, m_section->m_dataRuns.getCount() - 1};
            int count;
            while ((count = searchBounds[1] - searchBounds[0] + 1) > 4) {
                const int midPoint = (searchBounds[0] + searchBounds[1]) >> 1;
                const int delta = localIndex - runs[midPoint].getIndex();
                if (delta >= 0) {
                    if (delta < runs[midPoint].getCount()) {
                        data = &runs[midPoint];
                        // Q14: Leave the binary search past the linear scan.
                        goto found;
                    }
                    searchBounds[0] = midPoint + 1;
                } else
                    searchBounds[1] = midPoint;
            }
            runs += searchBounds[0];
            for (int i = 0; i < count; ++i, ++runs) {
                const int delta = localIndex - runs->getIndex();
                if (delta >= 0 && delta < runs->getCount()) {
                    data = runs;
                    break;
                }
            }
        found:
            return data->getValue();
        }

        // Q14: Put the shared vertex lookup in an accessor. The name is ours.
        __forceinline const hkUint64 &getSharedVertex(int index) const {
            return m_sharedVertices[m_sharedVerticesIndex[index]];
        }

        __forceinline void decodeVertex(int index, hkVector4f &vertexOut) const {
            if (index >= m_firstSharedIndex) {
                // Q14: Bind the shared word by reference before decoding it.
                const hkUint64 &shared = getSharedVertex(index);
                SharedCodec::decode(m_sharedParms, shared, vertexOut);
            } else {
                PackedCodec::decode(m_packedParms, m_packedVertices[index], vertexOut);
            }
        }

        __forceinline int decodePrimitive(int localIndex, hkVector4f *__restrict verticesOut) const {
            const Primitive &primitive = getPrimitive(localIndex);
            decodeVertex(primitive.m_indices[0], verticesOut[0]);
            decodeVertex(primitive.m_indices[1], verticesOut[1]);
            decodeVertex(primitive.m_indices[2], verticesOut[2]);
            decodeVertex(primitive.m_indices[3], verticesOut[3]);
            return primitive.m_indices[2] == primitive.m_indices[3] ? 1 : 2;
        }

        // Q14: Share one header accessor. The name is ours.
        __forceinline const hkUint16 *getCustomPrimitiveHeader(int localIndex) const {
            return &m_sharedVerticesIndex[getPrimitive(localIndex).m_indices[0]];
        }
        // Words of a custom primitive header: info, first vertex, half-float radius.
        __forceinline int getCustomPrimitiveType(int localIndex) const {
            return getCustomPrimitiveHeader(localIndex)[0] & 15;
        }
        __forceinline int getCustomPrimitiveCompressionMode(int localIndex) const {
            return (getCustomPrimitiveHeader(localIndex)[0] >> 4) & 3;
        }
        __forceinline int getCustomPrimitiveNumTags(int localIndex) const {
            return (getCustomPrimitiveHeader(localIndex)[0] >> 6) & 3;
        }
        // Local name for the radius read from the third header word.
        __forceinline float getCustomPrimitiveRadius(int localIndex) const {
            return reinterpret_cast<const hkHalf *>(
                       &getCustomPrimitiveHeader(localIndex)[2])
                ->getReal();
        }
        __forceinline int getCustomPrimitiveNumVertices(int localIndex) const {
            return getCustomPrimitiveHeader(localIndex)[0] >> 8;
        }

        __forceinline void getPrimitiveAabb(int localIndex, hkAabb &aabb) const {
            if (getPrimitiveType(localIndex) == Primitive::CUSTOM)
                m_section->getNodeAabb(getPrimitive(localIndex).m_indices[1], aabb);
            else
                m_section->getNodeAabb(m_section->findLeafByValue(localIndex), aabb);
        }

        // Narrow vertices run in reverse order within each 64-bit word.
        template <class T> static __forceinline int fetchIndex(int i) {
            enum { N = sizeof(hkUint64) / sizeof(T) };
            // Q14: Reverse in unsigned arithmetic, then use a signed subscript.
            return int((unsigned(i) & ~unsigned(N - 1)) - (unsigned(i) & unsigned(N - 1)) + unsigned(N - 1));
        }
        template <class CODEC, class T>
        __forceinline void decompressCustomPrimitiveVertices(const CodecParameters &parms, int numVertices,
                                                             const T *inputs,
                                                             hkVector4f *__restrict verticesOut) const {
            int i = 0;
            // Q14: Decode pairs before the single-vertex tail.
            for (; i < numVertices - 1; i += 2) {
                CODEC::decode(parms, inputs[fetchIndex<T>(i + 0)], verticesOut[i + 0]);
                CODEC::decode(parms, inputs[fetchIndex<T>(i + 1)], verticesOut[i + 1]);
            }
            for (; i < numVertices; ++i)
                CODEC::decode(parms, inputs[fetchIndex<T>(i)], verticesOut[i]);
        }

        __forceinline int getCustomPrimitiveVertices(int localIndex, const hkAabb &aabb,
                                                     hkVector4f *__restrict verticesOut, int maxVertices) const {
            const int numVertices = hkMath::min2(getCustomPrimitiveNumVertices(localIndex), maxVertices);
            // Q14: After the count, bind the primitive and its int header index. Read firstShared as hkUint16.
            const Primitive &primitive = getPrimitive(localIndex);
            const int headerIndex = primitive.m_indices[0];
            const hkUint16 firstShared = m_sharedVerticesIndex[headerIndex + 1];
            switch (getCustomPrimitiveCompressionMode(localIndex)) {
            case 0:
                decompressCustomPrimitiveVertices<SharedCodec>(m_sharedParms, numVertices,
                                                               &m_sharedVertices[firstShared], verticesOut);
                break;
            case 1: {
                CodecParameters codecParameters;
                PackedCodec::setupParameters(aabb, codecParameters);
                decompressCustomPrimitiveVertices<PackedCodec>(
                    codecParameters, numVertices,
                    reinterpret_cast<const unsigned *>(&m_sharedVertices[firstShared]), verticesOut);
            } break;
            case 2: {
                CodecParameters codecParameters;
                SmallCodec::setupParameters(aabb, codecParameters);
                decompressCustomPrimitiveVertices<SmallCodec>(
                    codecParameters, numVertices,
                    reinterpret_cast<const hkUint16 *>(&m_sharedVertices[firstShared]), verticesOut);
            } break;
            default: {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << "Compression method #" << getCustomPrimitiveCompressionMode(localIndex)
                     << " not implemented";
                if (hkError::messageError(0x902f09ed, assertBuf, str_P_P4_Other_DevRel_Clients_Bethesda_Insti, 499))
                    __debugbreak();
            } break;
            }
            return numVertices;
        }
    };
};
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned, hkUint64, 11, 21>,
                           hknpCompressedMeshShapeTreeDataRun> hknpCompressedMeshShapeTree;

struct hknpCompressedMeshShapeInternals : hknpCompositeShape {
    enum { MAX_VERTICES = 112 };
    typedef hknpCompressedMeshShapeTree::Decoder Decoder;
    struct BaseUnaryQuery;
    struct GetClosestPointsToConvexQueryBase;

    __forceinline int decodePrimitiveVertices(Decoder &decoder, int primitiveIndex,
                                              hkcdStaticMeshTreeBase::Primitive::Type primitiveType,
                                              hkcdVertex *__restrict vertexBuffer, int *__restrict numVerticesOut,
                                              float *__restrict convexRadiusOut) const {
        int numKeys = 1;
        float convexRadius = m_convexRadius;
        if (primitiveType != hkcdStaticMeshTreeBase::Primitive::CUSTOM) {
            decoder.decodePrimitive(primitiveIndex, vertexBuffer);
            // Q14: Write the four IDs before splitting a quad, then assign IDs again after the copies.
            vertexBuffer[0].setInt24W(0);
            vertexBuffer[1].setInt24W(1);
            vertexBuffer[2].setInt24W(2);
            vertexBuffer[3].setInt24W(3);
            if (primitiveType == hkcdStaticMeshTreeBase::Primitive::QUAD) {
                vertexBuffer[4] = vertexBuffer[0];
                vertexBuffer[5] = vertexBuffer[2];
                vertexBuffer[6] = vertexBuffer[3];
                vertexBuffer[7] = vertexBuffer[0];
                vertexBuffer[3] = vertexBuffer[0];
                vertexBuffer[0].setInt24W(0);
                vertexBuffer[1].setInt24W(1);
                vertexBuffer[2].setInt24W(2);
                vertexBuffer[3].setInt24W(0);
                vertexBuffer[4].setInt24W(0);
                vertexBuffer[5].setInt24W(1);
                vertexBuffer[6].setInt24W(2);
                vertexBuffer[7].setInt24W(0);
                // Q14: Write the key count after the second triangle.
                numKeys = 2;
            }
            *numVerticesOut = 4;
        } else {
            hkAabb aabb;
            if (decoder.getCustomPrimitiveCompressionMode(primitiveIndex) == 0)
                aabb.setEmpty();
            else
                decoder.getPrimitiveAabb(primitiveIndex, aabb);
            // Q14: Keep the decoded count fixed and advance only the output count while padding.
            const int numVertices =
                decoder.getCustomPrimitiveVertices(primitiveIndex, aabb, vertexBuffer, MAX_VERTICES);
            for (int i = 0; i < numVertices; ++i)
                vertexBuffer[i].setInt24W(i);
            *numVerticesOut = numVertices;
            while (*numVerticesOut & 3) {
                vertexBuffer[*numVerticesOut] = vertexBuffer[*numVerticesOut - 1];
                ++*numVerticesOut;
            }
            if (decoder.getCustomPrimitiveNumTags(primitiveIndex))
                convexRadius = decoder.getCustomPrimitiveRadius(primitiveIndex);
        }
        *convexRadiusOut = convexRadius;
        return numKeys;
    }
};
// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Distance/hkcdDistancePointTriangle.inl
static __forceinline hkBool32 hkcdPointTriangleProject(hkVector4fParameter x, hkVector4fParameter a,
                                                       hkVector4fParameter b, hkVector4fParameter c,
                                                       hkVector4f *__restrict projectionOut,
                                                       hkVector4f *__restrict triangleNormalOut = 0) {
    // Q14: Set W with scalar limits and use three paired dot products for the edge tests.
    hkVector4f loBounds;
    loBounds.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_0>(),
                      hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());
    hkVector4f hiBounds;
    hiBounds.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

    hkVector4f ab;
    ab.setSub(b, a);
    hkVector4f bc;
    bc.setSub(c, b);
    hkVector4f ca;
    ca.setSub(a, c);

    hkVector4f ax;
    ax.setSub(x, a);
    hkVector4f bx;
    bx.setSub(x, b);
    hkVector4f cx;
    cx.setSub(x, c);

    hkVector4f n;
    n.setCross(ab, bc);

    hkVector4f cab;
    cab.setCross(ab, ax);
    hkVector4f cbc;
    cbc.setCross(bc, bx);
    hkVector4f cca;
    cca.setCross(ca, cx);

    hkVector4f signs;
    hkVector4fUtil::dot3_3vs3(n, cab, n, cbc, n, cca, signs);

    hkBool32 isInside;
    if (signs.greater(loBounds).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        hkSimdFloat32 sol;
        sol.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(n.dot<3>(ax), n.lengthSquared<3>());
        projectionOut->setSubMul(x, n, sol);
        isInside = true;
    } else {
        isInside = false;
        hkVector4f dens;
        hkVector4fUtil::dot3_3vs3(ab, ab, bc, bc, ca, ca, dens);
        // Q14: Divide the edge numerators in place.
        hkVector4f sols;
        hkVector4fUtil::dot3_3vs3(ab, ax, bc, bx, ca, cx, sols);

        sols.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(sols, dens);
        sols.setClamped(sols, loBounds, hiBounds);

        hkVector4f prj0, prj1, prj2;
        prj0.setSubMul(ax, ab, sols.getComponent<0>());
        prj1.setSubMul(bx, bc, sols.getComponent<1>());
        prj2.setSubMul(cx, ca, sols.getComponent<2>());

        hkVector4f minProj = prj0;
        {
            hkVector4fComparison minProj_lt_prj1 = minProj.lengthSquared<3>().less(prj1.lengthSquared<3>());
            minProj.setSelect(minProj_lt_prj1, minProj, prj1);
        }
        {
            // Q14: Name the first squared distance and use self dot products for the last comparison.
            const hkSimdFloat32 minDistanceSq = minProj.dot<3>(minProj);
            hkVector4fComparison minProj_lt_prj2 = minDistanceSq.less(prj2.dot<3>(prj2));
            minProj.setSelect(minProj_lt_prj2, minProj, prj2);
        }

        projectionOut->setSub(x, minProj);
    }

    if (triangleNormalOut)
        *triangleNormalOut = n;
    return isInside;
}

// Local names in the inline helpers are ours unless listed in the symbols or the SDK.
// src: PC_PDB_2019 0x140067f60 (parameters and locals)
static __forceinline bool getClosestPoints(const hkcdVertex *queryVertices, int numQueryVertices,
                                           hkReal queryRadius, const hkcdVertex *targetVertices,
                                           int numTargetVertices, hkReal targetRadius,
                                           const hkTransformf &queryToTarget, hkSimdFloat32 *distance,
                                           hkVector4f *__restrict normal, hkVector4f *__restrict pointOnTarget) {
    // Q14: Convert the target radius first and accumulate the sum in the query radius vector.
    const hkSimdFloat32 radiusB = hkSimdFloat32::fromFloat(targetRadius);
    hkSimdFloat32 sumRadii = hkSimdFloat32::fromFloat(queryRadius);
    sumRadii.add(radiusB);
    if (numQueryVertices == 1 && numTargetVertices == 3) {
        hkVector4f center, closest;
        center._setTransformedPos(queryToTarget, queryVertices[0]);
        hkcdPointTriangleProject(center, targetVertices[0], targetVertices[1], targetVertices[2], &closest);
        // Q14: Reuse the center for the direction. Write the point and normal before the distance.
        center.sub(closest);
        const hkSimdFloat32 separation = center.normalizeWithLength<3>() - sumRadii;
        if (separation.isLess(*distance)) {
            pointOnTarget->setAddMul(closest, center, radiusB);
            *normal = center;
            *distance = separation;
            return true;
        }
        return false;
    }
    hkcdGsk::GetClosestPointInput input;
    input.m_aTb = queryToTarget;
    hkcdGsk::Cache cache;
    // Q14: Clear the vertex IDs together, then write the dimensions separately.
    memset(cache.m_vertexIds, 0, sizeof(cache.m_vertexIds));
    cache.m_dimAb = (1 << 6) | 1;
    hkcdGsk::GetClosestPointOutput output;
    hkcdGsk::GetClosestPointStatus status = hkcdGsk::getClosestPoint(
        targetVertices, numTargetVertices, queryVertices, numQueryVertices, input, &cache, output);
    const hkSimdFloat32 separation = output.m_distance - sumRadii;
    if (status <= hkcdGsk::STATUS_OK_FLAG && separation.isLess(*distance)) {
        pointOnTarget->setSubMul(output.m_pointAinA, output.m_normalInA, radiusB);
        *distance = separation;
        normal->setNeg<4>(output.m_normalInA);
        return true;
    }
    return false;
}

// Local name for the common result fields.
static __forceinline void setBodyInfo(hknpCollisionResult::BodyInfo &out, const hknpShapeQueryInfo &shape,
                                      const hknpQueryFilterData &filter) {
    out.m_bodyId = shape.m_body.val() ? shape.m_body->m_id : hknpBodyId(0x7fffffff);
    out.m_shapeKey = shape.m_shapeKeyPath.getKey();
    out.m_shapeMaterialId = filter.m_materialId;
    out.m_shapeCollisionFilterInfo = filter.m_collisionFilterInfo;
    out.m_shapeUserData = filter.m_userData;
}

// src: PC_PDB_2019 0x1414facd0 (parameters, locals and inline list)
static __forceinline bool getClosestPointsToTriangleWithScale(
    const hkcdVertex &queryShapeVertex, const hknpQueryFilterData &queryShapeFilterData,
    const hknpShapeQueryInfo &queryShapeInfo, const hkcdVertex *targetShapeVertices,
    const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
    const hkTransformf &queryToTarget, hknpCollisionQueryCollector *__restrict collector) {
    // Q14: Scale the query point in place.
    hkVector4f scaledQueryVertex = queryShapeVertex;
    if (queryShapeInfo.m_shapeIsScaled) {
        scaledQueryVertex.mul(queryShapeInfo.m_shapeScale);
        scaledQueryVertex.add(queryShapeInfo.m_shapeScaleOffset);
        scaledQueryVertex.setXYZ_W(scaledQueryVertex, queryShapeVertex);
    }

    // Q14: Bind scale and offset outside the triangle loop. Multiply by scale before adding the offset.
    hkcdVertex scaledTargetVertices[3];
    if (targetShapeInfo.m_shapeIsScaled) {
        const hkVector4f &scale = targetShapeInfo.m_shapeScale;
        const hkVector4f &offset = targetShapeInfo.m_shapeScaleOffset;
        for (int i = 0; i < 3; ++i) {
            hkVector4f scaledTargetVertex;
            scaledTargetVertex.setMul(scale, targetShapeVertices[i]);
            scaledTargetVertex.add(offset);
            scaledTargetVertices[i].setXYZ_W(scaledTargetVertex, targetShapeVertices[i]);
        }
        targetShapeVertices = scaledTargetVertices;
    }

    hkVector4f positionInShape;
    positionInShape._setTransformedPos(queryToTarget, scaledQueryVertex);
    hkVector4f pointOnTarget;
    hkcdPointTriangleProject(positionInShape, targetShapeVertices[0], targetShapeVertices[1],
                             targetShapeVertices[2], &pointOnTarget);
    // Q14: Reuse the transformed position for the displacement and unit direction.
    positionInShape.sub(pointOnTarget);
    const hkSimdFloat32 distanceSq = positionInShape.lengthSquared<3>();
    if (distanceSq.isLess(collector->getEarlyOutThreshold() * collector->getEarlyOutThreshold())) {
        hknpCollisionResult hit(hknpCollisionQueryType::GET_CLOSEST_POINTS);
        positionInShape.mul(distanceSq.sqrtInverse());
        // Q14: Write the point distance with a single-lane store.
        distanceSq.sqrt().store<1>(&hit.m_fraction.ref());
        hit.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld, pointOnTarget);
        hit.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), positionInShape);

        setBodyInfo(hit.m_queryBodyInfo, queryShapeInfo, queryShapeFilterData);
        setBodyInfo(hit.m_hitBodyInfo, targetShapeInfo, targetShapeFilterData);
        collector->addHit(hit);
    }
    return false;
}

// src: PC_PDB_2019 0x140068530 (parameters and locals)
static __forceinline bool getClosestPointsWithScale(
    const hkcdVertex *queryShapeVertices, int numQueryShapeVertices,
    const hknpQueryFilterData &queryShapeFilterData, const hknpShapeQueryInfo &queryShapeInfo,
    const hkcdVertex *targetShapeVertices, int numTargetShapeVertices,
    const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
    const hkTransformf &queryToTarget, hknpCollisionQueryCollector *__restrict collector) {
    // Q14: Bind scale and offset outside both loops and the source vertex inside each loop.
    if (queryShapeInfo.m_shapeIsScaled) {
        const hkVector4f &scale = queryShapeInfo.m_shapeScale;
        const hkVector4f &offset = queryShapeInfo.m_shapeScaleOffset;
        hkcdVertex *scaled = hkAllocateStack<hkcdVertex>(numQueryShapeVertices);
        for (int i = 0; i < numQueryShapeVertices; ++i) {
            hkVector4f vertex;
            const hkcdVertex &source = queryShapeVertices[i];
            vertex.setMul(scale, source);
            vertex.add(offset);
            scaled[i].setXYZ_W(vertex, source);
        }
        queryShapeVertices = scaled;
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        const hkVector4f &scale = targetShapeInfo.m_shapeScale;
        const hkVector4f &offset = targetShapeInfo.m_shapeScaleOffset;
        hkcdVertex *scaled = hkAllocateStack<hkcdVertex>(numTargetShapeVertices);
        for (int i = 0; i < numTargetShapeVertices; ++i) {
            hkVector4f vertex;
            const hkcdVertex &source = targetShapeVertices[i];
            vertex.setMul(scale, source);
            vertex.add(offset);
            scaled[i].setXYZ_W(vertex, source);
        }
        targetShapeVertices = scaled;
    }

    hkSimdFloat32 distance = collector->getEarlyOutThreshold();
    hkVector4f normal, position;
    normal.setZero();
    position.setZero();
    const bool hit = getClosestPoints(queryShapeVertices, numQueryShapeVertices, queryShapeInfo.m_shapeConvexRadius,
                                      targetShapeVertices, numTargetShapeVertices,
                                      targetShapeInfo.m_shapeConvexRadius, queryToTarget, &distance, &normal,
                                      &position);

    if (targetShapeInfo.m_shapeIsScaled)
        hkDeallocateStack(const_cast<hkcdVertex *>(targetShapeVertices), numTargetShapeVertices);
    if (queryShapeInfo.m_shapeIsScaled)
        hkDeallocateStack(const_cast<hkcdVertex *>(queryShapeVertices), numQueryShapeVertices);

    if (hit) {
        hknpCollisionResult collisionResult(hknpCollisionQueryType::GET_CLOSEST_POINTS);
        collisionResult.m_fraction = distance.getReal();
        collisionResult.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld, position);
        collisionResult.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), normal);

        setBodyInfo(collisionResult.m_queryBodyInfo, queryShapeInfo, queryShapeFilterData);
        setBodyInfo(collisionResult.m_hitBodyInfo, targetShapeInfo, targetShapeFilterData);
        collector->addHit(collisionResult);
        return true;
    }
    return false;
}

struct hknpCompressedMeshShapeInternals::BaseUnaryQuery {
    Decoder m_decoder;
    int m_bitsShift;
    const struct KeyMask *m_mask;

    __forceinline unsigned getPrimitiveKey(int index, int triangle) const {
        return (unsigned(m_decoder.m_sectionIndex) << 8) | (index * 2) | triangle;
    }

    __forceinline bool filterPrimitiveKey(const hknpShapeKeyMask *mask, unsigned key) const {
        return !mask || mask->isShapeKeyEnabled(key << m_bitsShift);
    }
};

struct hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryBase : BaseUnaryQuery {
    hknpCollisionQueryContext *m_queryContext;
    const hknpClosestPointsQuery *m_query;
    const hknpConvexShape *m_queryShape;
    const hknpShapeQueryInfo *m_queryShapeInfo;
    const hknpCompositeShape *m_targetShape;
    const hknpShapeQueryInfo *m_targetShapeInfo;
    const hknpShapeTagCodec *m_targetShapeTagCodec;
    const hknpQueryFilterData *m_targetShapeFilterData;
    hkTransformf m_queryToTarget;
    bool m_queryAndTargetSwapped;
    bool m_isQueryShapePoint;
    hknpCollisionQueryCollector *m_collector;

    unsigned processLeaf(int primitiveIndex);
};

// src: PC_PDB_2019 0x1415f4270
unsigned hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryBase::processLeaf(int primitiveIndex) {
    typedef hkcdStaticMeshTreeBase::Primitive Primitive;
    const Primitive::Type pType = m_decoder.getPrimitiveType(primitiveIndex);
    if (pType == Primitive::INVALID)
        return 1;

    hkcdVertex vertexBuffer[MAX_VERTICES];
    const hkcdVertex *vertices = vertexBuffer;
    int numVertices;
    // Q14: Keep the radius output alive across both keys. decodedRadius and numKeys here are our names.
    float decodedRadius;
    const hknpCompressedMeshShapeInternals *internals =
        static_cast<const hknpCompressedMeshShapeInternals *>(m_targetShape);
    const int numKeys = internals->decodePrimitiveVertices(m_decoder, primitiveIndex, pType, vertexBuffer,
                                                           &numVertices, &decodedRadius);

    const hkUint16 targetShapeTag = m_decoder.getPrimitiveData(primitiveIndex);
    const bool usePointDistanceCodePath =
        m_isQueryShapePoint && (pType == Primitive::TRIANGLE || pType == Primitive::QUAD);

    for (int i = 0; i < numKeys; ++i) {
        const unsigned targetPrimitiveKey = getPrimitiveKey(primitiveIndex, i);
        if (!filterPrimitiveKey(m_targetShapeInfo->m_shapeKeyMask, targetPrimitiveKey))
            continue;

        hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
        hknpShapeQueryInfo targetChildShapeInfo(*m_targetShapeInfo);
        targetChildShapeInfo.m_shapeKeyPath.appendSubKey(targetPrimitiveKey, m_targetShape->m_numShapeKeyBits);
        targetChildShapeInfo.m_shapeConvexRadius = decodedRadius;
        if (i == 1)
            vertices = &vertexBuffer[4];

        if (m_queryContext->m_shapeTagCodec) {
            m_targetShapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::GET_CLOSEST_POINTS,
                                          m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_targetShape,
                                          targetChildShapeInfo.m_shapeKeyPath.getKey(), 0,
                                          &targetChildShapeFilterData);
            if (m_query->m_filter) {
                // Q14: Copy each filter record as a unit and write the second shape before its key.
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = m_queryShape;
                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_targetShape;
                shapeFilterInputB.m_shape = 0;
                shapeFilterInputB.m_shapeKey = targetChildShapeInfo.m_shapeKeyPath.getKey();
                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::GET_CLOSEST_POINTS,
                                                           !m_queryAndTargetSwapped, shapeFilterInputA,
                                                           shapeFilterInputB))
                    continue;
            }
        }

        // Q14: Pass a fresh query shape info copy on both paths to reset its key mask.
        if (usePointDistanceCodePath) {
            getClosestPointsToTriangleWithScale(
                m_queryShape->getVertices()[0], m_query->m_filterData, hknpShapeQueryInfo(*m_queryShapeInfo),
                vertices, targetChildShapeFilterData, targetChildShapeInfo, m_queryToTarget, m_collector);
        } else {
            if (targetChildShapeInfo.m_shapeIsScaled && pType == Primitive::CUSTOM) {
                const int customPrimitiveType = m_decoder.getCustomPrimitiveType(primitiveIndex);
                hknpShapeUtil_calcScalingParameters(hknpShapeType::Enum(hknpCompressedMeshShapeInternals_s_customPrimitiveToShapeType[customPrimitiveType]), vertices, numVertices,
                              targetChildShapeInfo.m_shapeScaleMode, &targetChildShapeInfo.m_shapeScale,
                              &targetChildShapeInfo.m_shapeConvexRadius.ref(),
                              &targetChildShapeInfo.m_shapeScaleOffset);
            }

            getClosestPointsWithScale(m_queryShape->getVertices().begin(), m_queryShape->getVertices().m_size,
                                      m_query->m_filterData, hknpShapeQueryInfo(*m_queryShapeInfo), vertices,
                                      numVertices, targetChildShapeFilterData, targetChildShapeInfo,
                                      m_queryToTarget, m_collector);
        }
    }
    return 1;
}
