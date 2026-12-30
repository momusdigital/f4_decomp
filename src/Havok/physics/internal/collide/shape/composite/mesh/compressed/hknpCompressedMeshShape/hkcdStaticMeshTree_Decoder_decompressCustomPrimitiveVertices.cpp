// src: PC_PDB_2019 0x14159a5b0
// hkcdStaticMeshTree<CommonConfig<hkUint32,hkUint64,11,21>,hknpCompressedMeshShapeTreeDataRun>::Decoder::
//   decompressCustomPrimitiveVertices<VertexCODEC<hkUint32,11,11>,hkUint32>: decode 11:11:10 packed vertices
//   (two per qword, stored high to low) two at a time, then the odd one.
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

extern "C" const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX;
extern "C" const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY;
extern "C" const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ;

struct hkcdStaticMeshTreeBase
{
    // Private stand-in: per-section dequantization, offset then scale.
    struct CodecParameters
    {
        hkVector4f m_offset;
        hkVector4f m_scale;
    };

    template <typename T>
    static __forceinline const T& getPackedData(const T* data, int index)
    {
        const int numPerQword = sizeof(hkUint64) / sizeof(T);
        const hkUint32 u = hkUint32(index);
        index = int((u & ~hkUint32(numPerQword - 1)) + (numPerQword - 1) - (u & (numPerQword - 1)));
        return data[index];
    }

    template <typename T, int BX, int BY>
    struct VertexCODEC
    {
    };
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>
{
    static __forceinline void decode(const hkUint32& packed, hkVector4fParameter scale, hkVector4fParameter offset,
        hkVector4f& vertexOut)
    {
        hkIntVector iv;
        iv.load<1>(&packed);
        const hkIntVector& maskZ = (const hkIntVector&)hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ;
        const hkIntVector& maskY = (const hkIntVector&)hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY;
        const hkIntVector& maskX = (const hkIntVector&)hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX;
        hkIntVector z;
        z.setShiftRight32<22>(iv);
        z.setBroadcast<0>(z);
        z.setAnd(z, maskZ);
        hkIntVector y;
        y.setShiftRight32<11>(iv);
        y.setBroadcast<0>(y);
        y.setAnd(y, maskY);
        hkIntVector x;
        x.setAnd(iv, maskX);
        hkIntVector xyz;
        xyz.setOr(z, x);
        xyz.setOr(xyz, y);
        hkVector4f v;
        xyz.convertS32ToF32(v);
        v.mul(scale);
        v.add(offset);
        vertexOut = v;
    }
};

template <typename INDEX, typename KEY, int NUM_BITS_SECTION, int NUM_BITS_PRIMITIVE>
struct hkcdStaticMeshTreeCommonConfig
{
};

struct hknpCompressedMeshShapeTreeDataRun;

template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
    struct Decoder
    {
        template <typename CODEC, typename T>
        void decompressCustomPrimitiveVertices(const CodecParameters& params, int numVertices, const T* data,
            hkVector4f* __restrict vertices) const;
    };
};

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<hkUint32, hkUint64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> hkcdStaticMeshTreeCms;

template <>
template <>
void hkcdStaticMeshTreeCms::Decoder::decompressCustomPrimitiveVertices<hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>, hkUint32>(
    const CodecParameters& parms, int numVertices, const hkUint32* inputs, hkVector4f* __restrict verticesOut) const
{
    typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> CODEC;
    int i = 0;
    for (; i < numVertices - 1; i += 2)
    {
        CODEC::decode(getPackedData(inputs, i), parms.m_scale, parms.m_offset, verticesOut[i]);
        CODEC::decode(getPackedData(inputs, i + 1), parms.m_scale, parms.m_offset, verticesOut[i + 1]);
    }
    for (; i < numVertices; i++)
    {
        CODEC::decode(getPackedData(inputs, i), parms.m_scale, parms.m_offset, verticesOut[i]);
    }
}
