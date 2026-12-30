#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// Bit masks of the compressed vertex codecs (function-local constants of the decoders).
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ;

// src: PDB 1.10.155
struct hkcdStaticMeshTreeBase
{
	struct Section;

	struct CodecParameters
	{
		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	struct Primitive
	{
		unsigned __int8 m_indices[4];
	};

	template <typename PACKED_TYPE, int NUM_BITS_X, int NUM_BITS_Y>
	struct VertexCODEC
	{
	};

	// 21 bits per axis, packed into one 64-bit shared vertex.  // src: PDB 1.10.155
	template <>
	struct VertexCODEC<unsigned __int64, 21, 21>
	{
		static __forceinline void decode(const unsigned __int64& packedValue, __m128i maskX, __m128i maskY, __m128i maskZ,
		                                 const CodecParameters& parms, hkVector4f& vertexOut)
		{
			const __m128i packed = _mm_castpd_si128(_mm_load_sd((const double*)&packedValue));
			const __m128i axisZ = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(packed, 10), 0x55), maskZ);
			const __m128i axisX = _mm_and_si128(packed, maskX);
			const __m128i axisY = _mm_and_si128(_mm_srli_epi32(_mm_slli_si128(packed, 2), 5), maskY);
			const __m128i bits = _mm_or_si128(_mm_or_si128(axisZ, axisX), axisY);
			vertexOut.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(bits), parms.m_scale.m_quad), parms.m_origin.m_quad);
		}
	};

	// 11 bits per axis, packed into one 32-bit packed vertex.  // src: PDB 1.10.155
	template <>
	struct VertexCODEC<unsigned int, 11, 11>
	{
		static __forceinline void decode(const unsigned int& packedValue, __m128i maskX, __m128i maskY, __m128i maskZ,
		                                 const CodecParameters& parms, hkVector4f& vertexOut)
		{
			const __m128i packed = _mm_castps_si128(_mm_load_ss((const float*)&packedValue));
			const __m128i axisZ = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(packed, 22), 0), maskZ);
			const __m128i axisX = _mm_and_si128(packed, maskX);
			const __m128i axisY = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(packed, 11), 0), maskY);
			const __m128i bits = _mm_or_si128(_mm_or_si128(axisZ, axisX), axisY);
			vertexOut.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(bits), parms.m_scale.m_quad), parms.m_origin.m_quad);
		}
	};
};

// src: PDB 1.10.155
template <typename PACKED_TYPE, typename SHARED_PACKED_TYPE, int NUM_BITS_PACKED, int NUM_BITS_SHARED>
struct hkcdStaticMeshTreeCommonConfig
{
};

struct hknpCompressedMeshShapeTreeDataRun;

// src: PDB 1.10.155
template <typename CONFIG, typename PRIMITIVE_DATA_RUN>
struct hkcdStaticMeshTree
{
	struct Decoder
	{
		hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;
		hkcdStaticMeshTreeBase::CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const hkcdStaticMeshTreeBase::Primitive* m_primitives;
		const unsigned int* m_packedVertices;
		const unsigned __int64* m_sharedVertices;
		const unsigned __int16* m_sharedVerticesIndex;
		const PRIMITIVE_DATA_RUN* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;

		// Decodes the vertices of one triangle; returns how many of them are distinct.  // src: PC_PDB_2019 0x1415e2140
		int decodePrimitive(int localIndex, hkVector4f* __restrict verticesOut) const
		{
			const hkcdStaticMeshTreeBase::Primitive* primitive = &m_primitives[localIndex];
			const int firstSharedIndex = m_firstSharedIndex;

			// Both codecs' masks are read once, before the per-vertex stores.
			const __m128i sharedMaskZ = hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ;
			const __m128i sharedMaskY = hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY;
			const __m128i sharedMaskX = hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX;
			const __m128i packedMaskZ = hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ;
			const __m128i packedMaskY = hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY;
			const __m128i packedMaskX = hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX;

			const int index0 = primitive->m_indices[0];
			if (index0 >= firstSharedIndex)
			{
				const unsigned int sharedIndex = m_sharedVerticesIndex[index0];
				hkcdStaticMeshTreeBase::VertexCODEC<unsigned __int64, 21, 21>::decode(m_sharedVertices[sharedIndex],
					sharedMaskX, sharedMaskY, sharedMaskZ, m_sharedParms, verticesOut[0]);
			}
			else
				hkcdStaticMeshTreeBase::VertexCODEC<unsigned int, 11, 11>::decode(m_packedVertices[index0],
					packedMaskX, packedMaskY, packedMaskZ, m_packedParms, verticesOut[0]);

			const int index1 = primitive->m_indices[1];
			if (index1 >= firstSharedIndex)
			{
				const unsigned int sharedIndex = m_sharedVerticesIndex[index1];
				hkcdStaticMeshTreeBase::VertexCODEC<unsigned __int64, 21, 21>::decode(m_sharedVertices[sharedIndex],
					sharedMaskX, sharedMaskY, sharedMaskZ, m_sharedParms, verticesOut[1]);
			}
			else
				hkcdStaticMeshTreeBase::VertexCODEC<unsigned int, 11, 11>::decode(m_packedVertices[index1],
					packedMaskX, packedMaskY, packedMaskZ, m_packedParms, verticesOut[1]);

			const int index2 = primitive->m_indices[2];
			if (index2 >= firstSharedIndex)
			{
				const unsigned int sharedIndex = m_sharedVerticesIndex[index2];
				hkcdStaticMeshTreeBase::VertexCODEC<unsigned __int64, 21, 21>::decode(m_sharedVertices[sharedIndex],
					sharedMaskX, sharedMaskY, sharedMaskZ, m_sharedParms, verticesOut[2]);
			}
			else
				hkcdStaticMeshTreeBase::VertexCODEC<unsigned int, 11, 11>::decode(m_packedVertices[index2],
					packedMaskX, packedMaskY, packedMaskZ, m_packedParms, verticesOut[2]);

			const int index3 = primitive->m_indices[3];
			if (index3 >= firstSharedIndex)
			{
				const unsigned int sharedIndex = m_sharedVerticesIndex[index3];
				hkcdStaticMeshTreeBase::VertexCODEC<unsigned __int64, 21, 21>::decode(m_sharedVertices[sharedIndex],
					sharedMaskX, sharedMaskY, sharedMaskZ, m_sharedParms, verticesOut[3]);
			}
			else
				hkcdStaticMeshTreeBase::VertexCODEC<unsigned int, 11, 11>::decode(m_packedVertices[index3],
					packedMaskX, packedMaskY, packedMaskZ, m_packedParms, verticesOut[3]);

			return 1 + ((unsigned __int8)index2 != (unsigned __int8)index3);
		}
	};
};

template struct hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::Decoder;
