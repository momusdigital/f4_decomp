// Functions of Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpCompressedMeshShape
#include "f4_common.h"
#include "hkcdRay.h"
#include <string.h>
#include "hknpCollisionTypes.h"

// @f4 0x1415e28d0  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShapeInternals.inl:402
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpCompressedMeshShape
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HKMASKALIGN_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x1415e28d0. Layouts from Mathisto.
// Mesh codecs adapted from this worker's 1415fce10 candidate 867.
extern "C" const char str_P_P4_Other_DevRel_Clients_Bethesda_Insti[], str_Compression_method[], str_not_implemented[];
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort;


struct hkcdStaticMeshTreeBase
{
	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (m_indices[0] == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
	};
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>
{
	static __forceinline void decode(const hkUint32& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<1>(&packed);
		hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ);
		hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY);
		hkIntVector x; x.setAnd(value, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX);
		hkIntVector xyz; xyz.setOr(z, x); xyz.setOr(xyz, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		hkVector4f result; result.setAddMul(offset, v, scale);
		vertexOut = result;
	}

	static __forceinline void decode(const hkUint32& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>
{
	static __forceinline void decode(const hkUint64& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<2>(reinterpret_cast<const hkUint32*>(&packed));
		hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ);
		hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY);
		hkIntVector x; x.setAnd(value, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX);
		hkIntVector xyz; xyz.setOr(z, x); xyz.setOr(xyz, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		hkVector4f result; result.setAddMul(offset, v, scale);
		vertexOut = result;
	}

	static __forceinline void decode(const hkUint64& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> hkcdPackedVertexCodec;
typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> hkcdSharedVertexCodec;

namespace hkcdStaticTree
{
	struct Codec3Axis4
	{
		hkUint8 m_xyz[3];
		hkUint8 m_data;
	};

	class DynamicStorage4
	{
		public:

			hkArray<Codec3Axis4> m_nodes;
			hkAabb m_domain;
	};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		void getNodeAabb(int nodeIndex, hkAabb& bounds) const;
	};
}

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hkcdStaticMeshSection : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
{
	hkFloat32 m_codecParms[6];
	hkUint32 m_firstPackedVertex;
	hkUint32 m_sharedVertices;
	hkUint32 m_primitives;
	hkUint32 m_dataRuns;
	hkUint8 m_numPackedVertices;
	hkUint8 m_numSharedIndices;
	hkUint16 m_leafIndex;
	hkUint8 m_page;
	hkUint8 m_flags;
	hkUint8 m_layerData;
	hkUint8 m_unusedData;

	__forceinline int getNumDataRuns() const { return m_dataRuns & 0xff; }
};


template <typename Packed, typename Shared, int P, int S> struct hkcdStaticMeshTreeCommonConfig {};
template <class Config, class Run>
class hkcdStaticMeshTree {
public:
    struct __declspec(align(16)) Decoder {
        typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
		hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
		const hkcdStaticMeshTree* m_mesh;
		const hkcdStaticMeshSection* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
    __forceinline int findNode(int primitiveIndex) const
    {
        const int n = m_section->m_nodes.getSize();
        for (int i = 0; i < n; ++i) {
            const hkUint8 data = m_section->m_nodes[i].m_data;
            if (!(data & 1) && primitiveIndex == (data >> 1))
                return i;
        }
        return -1;
    }

    __forceinline void getPrimitiveAabb(int primitiveIndex, hkAabb& bounds) const
    {
        const Primitive& primitive = m_primitives[primitiveIndex];
        if (primitive.getType() == Primitive::CUSTOM)
            m_section->getNodeAabb(m_primitives[primitiveIndex].m_indices[1], bounds);
        else
            m_section->getNodeAabb(findNode(primitiveIndex), bounds);
    }
		__forceinline void decodeVertex(int index, hkVector4f& vertexOut) const
		{
			if (index >= m_firstSharedIndex)
			{
				hkcdSharedVertexCodec::decode(m_sharedVertices[m_sharedVerticesIndex[index]], m_sharedDecoder, vertexOut);
			}
			else
			{
				hkcdPackedVertexCodec::decode(m_packedVertices[index], m_decoder, vertexOut);
			}
		}

		__forceinline const hkUint16* getCustomPrimitive(int primitiveIndex) const
		{
			return &m_sharedVerticesIndex[m_primitives[primitiveIndex].m_indices[0]];
		}

		template <int N>
		static __forceinline int fetchIndex(hkUint32 i) { return int((i & ~(N-1)) + (N-1) - (i & (N-1))); }

		static __forceinline void decodeVertex16(hkUint32 packed, hkVector4fParameter offset, hkVector4fParameter scale, hkcdVertex& vertexOut)
		{
			hkIntVector xyz; xyz.set(packed & 0x1f, (packed >> 5) & 0x1f, packed >> 10, 0);
			hkVector4f v; xyz.convertS32ToF32(v);
			vertexOut.setAddMul(offset, v, scale);
		}

		__forceinline int decodeCustomPrimitiveVertices(int primitiveIndex, hkUint16 info, const hkAabb& aabb, int maxVertices, hkcdVertex* __restrict verticesOut) const
		{
			const int customIndex = m_primitives[primitiveIndex].m_indices[0];
			const int count = hkMath::min2(int(info >> 8), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[customIndex + 1];
			switch ((info >> 4) & 3)
			{
				case 0:
				{
					const hkUint64* data = &m_sharedVertices[dataOffset];
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
						hkcdSharedVertexCodec::decode(data[i + 1], m_sharedDecoder, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
					}
				}
				break;

				case 1:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint);
					const hkUint32* data32 = reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				case 2:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort);
					const hkUint16* data16 = reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						decodeVertex16(data16[fetchIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
						decodeVertex16(data16[fetchIndex<4>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						decodeVertex16(data16[fetchIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				default:
				{
                    char assertBuf[512];
                    hkErrStream ostr(assertBuf, sizeof(assertBuf));
                    const int method = (getCustomPrimitive(primitiveIndex)[0] >> 4) & 3;
                    ostr << str_Compression_method << method << str_not_implemented;
                    if (hkError::messageError(0x902f09ed, assertBuf, str_P_P4_Other_DevRel_Clients_Bethesda_Insti, 499))
                        __debugbreak();
				}
				break;
			}
			return count;
		}

    };
};
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<hkUint32, hkUint64, 11, 21>,
    hknpCompressedMeshShapeTreeDataRun>::Decoder MeshDecoder;
static_assert(sizeof(MeshDecoder)==144, "Decoder layout");

class hknpCompressedMeshShapeInternals {
    char shapeHeader[20];
    float m_convexRadius;
    char remainingShape[136];
public:
    typedef hkcdStaticMeshTreeBase::Primitive Primitive;
    int decodePrimitiveVertices(MeshDecoder& decoder, int primitiveIndex, Primitive::Type primitiveType,
        hkcdVertex* __restrict vertexBuffer, int* __restrict numVerticesOut, float* __restrict convexRadiusOut) const;
};

static inline void setTriangleIds(hkcdVertex* vertices)
{
    vertices[0].setInt24W(0);
    vertices[1].setInt24W(1);
    vertices[2].setInt24W(2);
    vertices[3].setInt24W(0);
}

int hknpCompressedMeshShapeInternals::decodePrimitiveVertices(MeshDecoder& decoder,
    int primitiveIndex, Primitive::Type primitiveType, hkcdVertex* __restrict vertexBuffer,
    int* __restrict numVerticesOut, float* __restrict convexRadiusOut) const
{
    int numKeys = 1;
    float convexRadius = m_convexRadius;
    if (primitiveType != Primitive::CUSTOM) {
        const Primitive& primitive = decoder.m_primitives[primitiveIndex];
        decoder.decodeVertex(primitive.m_indices[0], vertexBuffer[0]);
        decoder.decodeVertex(primitive.m_indices[1], vertexBuffer[1]);
        decoder.decodeVertex(primitive.m_indices[2], vertexBuffer[2]);
        decoder.decodeVertex(primitive.m_indices[3], vertexBuffer[3]);
        vertexBuffer[0].setInt24W(0);
        vertexBuffer[1].setInt24W(1);
        vertexBuffer[2].setInt24W(2);
        vertexBuffer[3].setInt24W(3);
        if (primitiveType == Primitive::QUAD) {
            numKeys = 2;
            vertexBuffer[4] = vertexBuffer[0];
            vertexBuffer[5] = vertexBuffer[2];
            vertexBuffer[6] = vertexBuffer[3];
            vertexBuffer[7] = vertexBuffer[0];
            vertexBuffer[3] = vertexBuffer[0];
            setTriangleIds(vertexBuffer);
            setTriangleIds(vertexBuffer + 4);
        }
        *numVerticesOut = 4;
    } else {
        hkAabb aabb;
        if ((decoder.getCustomPrimitive(primitiveIndex)[0] & 0x30) == 0)
            aabb.setEmpty();
        else {
            hkAabb nodeBounds;
            decoder.getPrimitiveAabb(primitiveIndex, nodeBounds);
            aabb = nodeBounds;
        }
        int numVertices = decoder.decodeCustomPrimitiveVertices(primitiveIndex,
            decoder.getCustomPrimitive(primitiveIndex)[0], aabb, 112, vertexBuffer);
        for (int i = 0; i < numVertices; ++i)
            vertexBuffer[i].setInt24W(i);
        while (numVertices & 3) {
            vertexBuffer[numVertices] = vertexBuffer[numVertices - 1];
            ++numVertices;
        }
        *numVerticesOut = numVertices;
        const hkUint16* header = decoder.getCustomPrimitive(primitiveIndex);
        if (header[0] & 0xc0) {
            hkHalf radius;
            memcpy(&radius, header + 2, sizeof(radius));
            convexRadius = radius.getReal();
        }
    }
    *convexRadiusOut = convexRadius;
    return numKeys;
}
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
