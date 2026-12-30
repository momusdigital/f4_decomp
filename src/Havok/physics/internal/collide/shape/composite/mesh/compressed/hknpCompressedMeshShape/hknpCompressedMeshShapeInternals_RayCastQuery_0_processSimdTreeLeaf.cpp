#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpCompressedMeshShape
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "hkcdRay.h"
#include "shared/hkBitFieldStorage.h"
#include "types/hkRefCountedProperties.h"
#include "types/hknpBodyIdBaseDiscriminant.h"

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];
extern const hkSimdFloat32 hkcdRayCastTriangle_g_tolerance;

class hkcdVertex : public hkVector4f
{
public:
	__forceinline void assign(const hkVector4f& v) { m_quad = v.m_quad; }
	__forceinline hkcdVertex& operator=(const hkVector4f& v) { assign(v); return *this; }
};

template <typename T>
class hkRelArray
{
public:
	__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }
	__forceinline int getSize() const { return m_size; }
	__forceinline void _setSize(int size) { m_size = hkUint16(size); }
	__forceinline void _setOffset(int offset) { m_offset = hkUint16(offset); }

	hkUint16 m_size;
	hkUint16 m_offset;
};

namespace hkcdStaticTree
{
struct Codec3Axis
{
	hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

	hkUint8 m_xyz[3];

	static void unpack(const hkAabb& parent, const Codec3Axis& node, hkAabb& aabbOut);
};

struct Codec3Axis4 : Codec3Axis
{
	hkUint8 m_data;

	__forceinline hkUint32 isInternal() const { return m_data & 1; }
	__forceinline int getDelta() const { return m_data & 0xfe; }
	__forceinline int getData() const { return m_data >> 1; }
};

struct Codec3Axis5 : Codec3Axis
{
	hkUint8 m_hiData;
	hkUint8 m_loData;
};

template <typename CodecType>
struct DynamicStorage
{
	typedef CodecType Codec;

	hkArray<CodecType, hkContainerHeapAllocator> m_nodes;

	__forceinline int getNumNodes() const { return m_nodes.getSize(); }
	__forceinline const CodecType* getNode(int index, bool /*useCache*/ = true) const { return &m_nodes[index]; }
};

class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
{
};

class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
{
};

template <typename StorageType>
class Tree : public StorageType
{
public:
	typedef typename StorageType::Codec Codec;

	struct Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		hkAabb m_aabb;
		hkPadSpu<int> m_index;

		__forceinline Slot() {}
		__forceinline const Slot& operator=(const Slot& s)
		{
			m_aabb = s.m_aabb;
			m_index = s.m_index;
			return *this;
		}
	};

	struct NodeContext : Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		const Codec* m_node;

		__forceinline NodeContext() {}
		__forceinline const NodeContext& operator=(const NodeContext& s)
		{
			m_aabb = s.m_aabb;
			m_index = s.m_index;
			m_node = s.m_node;
			return *this;
		}
		__forceinline const Codec* operator->() const { return m_node; }
	};

	hkAabb m_domain;

	__forceinline bool isEmpty() const { return this->m_nodes.isEmpty(); }
	__forceinline hkUint32 isInternal(const NodeContext& context) const { return context->isInternal(); }

	__forceinline void initializeRootContext(NodeContext& context, bool /*useCache*/ = true) const
	{
		context.m_aabb = m_domain;
		context.m_node = this->m_nodes.begin();
		context.m_index = 0;
	}

	__forceinline void fetchChildren(const NodeContext& context, NodeContext* children, bool useCache = true) const
	{
		children[0].m_index = context.m_index + 1;
		children[1].m_index = context.m_index + context->getDelta();
		children[0].m_node = this->getNode(children[0].m_index, useCache);
		children[1].m_node = this->getNode(children[1].m_index, useCache);
		Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
	}

	__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool useCache = true) const
	{
		context.m_index = slot.m_index;
		context.m_node = this->getNode(slot.m_index, useCache);
		context.m_aabb = slot.m_aabb;
	}

	__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
	{
		slot = context;
	}

	template <typename QueryType>
	__forceinline void processLeaf(const NodeContext& context, QueryType& query) const
	{
		query.processLeaf(context);
	}

	int findLeafByValue(int value) const;
	void getNodeAabb(int nodeIndex, hkAabb& aabbOut) const;
};

template <typename StorageType>
inline int Tree<StorageType>::findLeafByValue(int value) const
{
	for (int i = 0; i < this->m_nodes.getSize(); ++i)
	{
		const Codec& node = this->m_nodes[i];
		if (!node.isInternal() && value == node.getData())
		{
			return i;
		}
	}
	return -1;
}

template <typename StorageType>
void Tree<StorageType>::getNodeAabb(int nodeIndex, hkAabb& aabbOut) const
{
	hkAabb aabb = this->m_domain;
	int index = 0;
	while (index != nodeIndex)
	{
		const Codec& node = this->m_nodes[index];
		const int children[2] = { index + 1, index + node.getDelta() };
		index = children[nodeIndex >= children[1] ? 1 : 0];
		hkAabb childAabb;
		Codec3Axis::unpack(aabb, this->m_nodes[index], childAabb);
		aabb = childAabb;
	}
	aabbOut = aabb;
}
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters
	{
		__forceinline CodecParameters()
		{
			m_origin.setZero();
			m_scale.setZero();
		}

		__forceinline void load(const float* const parms)
		{
			m_origin.load<4, HK_IO_NATIVE_ALIGNED>(parms);
			m_scale.load<3, HK_IO_NATIVE_ALIGNED>(parms + 3);
			m_scale.zeroComponent<3>();
		}

		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		static __forceinline Type getType(int a, int b, int c, int d)
		{
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == b)
			{
				return INVALID;
			}
			return QUAD;
		}

		__forceinline Type getType() const { return getType(getIndex(0), getIndex(1), getIndex(2), getIndex(3)); }
		__forceinline hkUint8 getIndex(int i) const { return m_indices[i]; }

		hkUint8 m_indices[4];
	};

	// Q14: the named locals of this function are our choice; they are not known from the game
	template <int N>
	static __forceinline int fetchIndex(int i)
	{
		const int offset = i & (N - 1);
		return (i & ~(N - 1)) - offset + (N - 1);
	}

	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
		enum
		{
			BITS_Z = sizeof(T) * 8 - BITS_X - BITS_Y,
			MASK_X = (1 << BITS_X) - 1,
			MASK_Y = (1 << BITS_Y) - 1,
			MASK_Z = (1 << BITS_Z) - 1
		};

		static __forceinline void setupParameters(const hkAabb& aabb, CodecParameters& config)
		{
			static __declspec(align(16)) const hkFloat32 invBitScalesBuffer[4] = {
				1.0f / hkFloat32(MASK_X),
				1.0f / hkFloat32(MASK_Y),
				1.0f / hkFloat32(MASK_Z),
				1.0f
			};
			config.m_scale.setSub(aabb.m_max, aabb.m_min);
			config.m_origin = aabb.m_min;
			config.m_scale.mul(reinterpret_cast<const hkVector4f&>(invBitScalesBuffer));
		}

		static __forceinline void decode(const CodecParameters& decoder, const T& vertex, hkVector4f& output)
		{
			static __declspec(align(16)) const hkUint32 maskX[4] = { MASK_X, 0, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskY[4] = { 0, MASK_Y, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, MASK_Z, 0 };
			hkVector4f v;
			if (sizeof(T) == 2)
			{
				hkIntVector xyz; xyz.set(int(vertex & MASK_X), int((vertex >> BITS_X) & MASK_Y), int(vertex >> (BITS_X + BITS_Y)), 0);
				xyz.convertS32ToF32(v);
			}
			else if (sizeof(T) == 4)
			{
				hkIntVector value; value.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector x; x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
				hkIntVector xyz; xyz.setOr(z, x); xyz.setOr(xyz, y);
				xyz.convertS32ToF32(v);
			}
			else
			{
				hkIntVector value; value.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
				hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector shifted; shifted.setShiftRight128<2>(value);
				hkIntVector y; y.setShiftRight32<5>(shifted); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector x; x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
				hkIntVector xyz; xyz.setOr(z, x); xyz.setOr(xyz, y);
				xyz.convertS32ToF32(v);
			}
			output.setAddMul(decoder.m_origin, v, decoder.m_scale);
		}
	};

	struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices
		{
			hkUint32 m_data;
		};
		struct Primitives
		{
			hkUint32 m_data;
		};
		struct DataRuns
		{
			hkUint32 m_data;
			__forceinline int getCount() const { return m_data & 0xff; }
		};

		float m_codecParms[6];
		hkUint32 m_firstPackedVertex;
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

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

template <typename TypeA, typename TypeB, int BitsA, int BitsB>
struct hkcdStaticMeshTreeCommonConfig
{
};

struct hknpCompressedMeshShapeTreeDataRunData
{
	hkUint16 m_value;
	__forceinline operator hkUint16() const { return m_value; }
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hknpCompressedMeshShapeTreeDataRunData m_value;
	hkUint8 m_index;
	hkUint8 m_count;

	__forceinline int getIndex() const { return m_index; }
	__forceinline int getCount() const { return m_count; }
	__forceinline const hknpCompressedMeshShapeTreeDataRunData& getValue() const { return m_value; }
};

template <typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> PackedCodec;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> SharedCodec;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5> Custom16Codec;

		CodecParameters m_sharedParms;
		CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DataRunType* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;

		__forceinline void setSection(int sectionIndex, bool force)
		{
			if (sectionIndex != m_sectionIndex || (force && m_nodeSectionIndex != sectionIndex))
			{
				m_section = &m_mesh->m_sections[sectionIndex];
				m_nodeSectionIndex = sectionIndex;
				m_sectionIndex = sectionIndex;
				m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
				m_sharedVertices = m_mesh->m_sharedVertices.begin() + (int(m_section->m_page) << 16);
				m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + (m_section->m_sharedVertices.m_data >> 8);
				m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + (m_section->m_dataRuns.m_data >> 8);
				m_firstSharedIndex = m_section->m_sharedVertices.m_data & 0xff;
				m_primitives = m_mesh->m_primitives.begin() + (m_section->m_primitives.m_data >> 8);
				m_packedParms.load(m_section->m_codecParms);
				const int sharedBase = static_cast<hkUint8>(m_section->m_sharedVertices.m_data);
				m_sharedVerticesIndex = m_sharedVerticesIndex - sharedBase;
			}
		}

		__forceinline const Primitive* getPrimitive(int primitiveIndex) const { return &m_primitives[primitiveIndex]; }
		__forceinline Primitive::Type getPrimitiveType(int primitiveIndex) const { return getPrimitive(primitiveIndex)->getType(); }

		// Q14: the named locals of this function are our choice; they are not known from the game
		__forceinline void decodeVertex(int index, hkVector4f& vertexOut) const
		{
			if (index >= m_firstSharedIndex)
			{
				const int sharedIndex = m_sharedVerticesIndex[index];
				SharedCodec::decode(m_sharedParms, m_sharedVertices[sharedIndex], vertexOut);
			}
			else
			{
				PackedCodec::decode(m_packedParms, m_packedVertices[index], vertexOut);
			}
		}

		__forceinline int decodePrimitive(int primitiveIndex, hkVector4f* __restrict verticesOut) const
		{
			const Primitive& p = *getPrimitive(primitiveIndex);
			decodeVertex(p.getIndex(0), verticesOut[0]);
			decodeVertex(p.getIndex(1), verticesOut[1]);
			decodeVertex(p.getIndex(2), verticesOut[2]);
			decodeVertex(p.getIndex(3), verticesOut[3]);
			return p.getIndex(2) != p.getIndex(3) ? 2 : 1;
		}

		__forceinline hkUint32 getPrimitiveKey(int primitiveIndex, int triIndex = 0) const
		{
			return (hkUint32(m_sectionIndex) << 8) | (primitiveIndex << 1) | triIndex;
		}

		__forceinline hkUint16 getCustomPrimitiveHeader(int primitiveIndex) const
		{
			return m_sharedVerticesIndex[m_primitives[primitiveIndex].getIndex(0)];
		}

		__forceinline const hkUint16& getCustomPrimitiveTag(int primitiveIndex, int tagIndex) const
		{
			return m_sharedVerticesIndex[m_primitives[primitiveIndex].getIndex(0) + 2 + tagIndex];
		}

		__forceinline int getCustomPrimitiveNumTags(int primitiveIndex) const
		{
			return (getCustomPrimitiveHeader(primitiveIndex) >> 6) & 3;
		}

		__forceinline int getCustomPrimitiveCompressionMode(int primitiveIndex) const
		{
			return (getCustomPrimitiveHeader(primitiveIndex) >> 4) & 3;
		}

		__forceinline int getCustomPrimitiveNumVertices(int primitiveIndex) const
		{
			return getCustomPrimitiveHeader(primitiveIndex) >> 8;
		}

		__forceinline int getCustomPrimitiveType(int primitiveIndex) const
		{
			return getCustomPrimitiveHeader(primitiveIndex) & 0xf;
		}

		__forceinline void getPrimitiveAabb(int primitiveIndex, hkAabb& aabbOut) const
		{
			if (getPrimitiveType(primitiveIndex) == Primitive::CUSTOM)
			{
				m_section->getNodeAabb(m_primitives[primitiveIndex].getIndex(1), aabbOut);
			}
			else
			{
				m_section->getNodeAabb(m_section->findLeafByValue(primitiveIndex), aabbOut);
			}
		}

		template <typename CODEC, typename STORAGE>
		__forceinline void decompressCustomPrimitiveVertices(const CodecParameters& parms, int count, const STORAGE* data, hkVector4f* __restrict verticesOut) const
		{
			enum { SWAP_N = sizeof(hkUint64) / sizeof(STORAGE) };
			int i = 0;
			for (; i < count - 1; i += 2)
			{
				CODEC::decode(parms, data[hkcdStaticMeshTreeBase::fetchIndex<SWAP_N>(i)], verticesOut[i]);
				CODEC::decode(parms, data[hkcdStaticMeshTreeBase::fetchIndex<SWAP_N>(i + 1)], verticesOut[i + 1]);
			}
			for (; i < count; ++i)
			{
				CODEC::decode(parms, data[hkcdStaticMeshTreeBase::fetchIndex<SWAP_N>(i)], verticesOut[i]);
			}
		}

		__forceinline int getCustomPrimitiveVertices(int primitiveIndex, const hkAabb& aabb, hkVector4f* __restrict verticesOut, int maxVertices) const
		{
			const int count = hkMath::min2(getCustomPrimitiveNumVertices(primitiveIndex), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[m_primitives[primitiveIndex].getIndex(0) + 1];
			switch (getCustomPrimitiveCompressionMode(primitiveIndex))
			{
			case 0:
				{
					const hkUint64* data = &m_sharedVertices[dataOffset];
					decompressCustomPrimitiveVertices<SharedCodec, hkUint64>(m_sharedParms, count, data, verticesOut);
				}
				break;

			case 1:
				{
					CodecParameters config;
					PackedCodec::setupParameters(aabb, config);
					const hkUint32* data32 = reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]);
					decompressCustomPrimitiveVertices<PackedCodec, hkUint32>(config, count, data32, verticesOut);
				}
				break;

			case 2:
				{
					CodecParameters config;
					Custom16Codec::setupParameters(aabb, config);
					const hkUint16* data16 = reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]);
					decompressCustomPrimitiveVertices<Custom16Codec, hkUint16>(config, count, data16, verticesOut);
				}
				break;

			default:
				{
					char assertBuf[512];
					hkErrStream ostr(assertBuf, sizeof(assertBuf));
					ostr << "Compression method #" << getCustomPrimitiveCompressionMode(primitiveIndex) << " not implemented";
					if (hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499))
					{
						__debugbreak();
					}
				}
				break;
			}
			return count;
		}

		__forceinline const DataRunType* findPrimitiveDataRun(int primitiveIndex) const
		{
			const DataRunType* runs = m_primitiveDataRuns;
			const DataRunType* found = 0;
			int lo = 0;
			int hi = m_section->m_dataRuns.getCount() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = primitiveIndex - runs[mid].getIndex();
				if (offset >= 0)
				{
					if (offset < runs[mid].getCount())
					{
						return &runs[mid];
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			const DataRunType* run = &runs[lo];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->getIndex();
				if (offset >= 0 && offset < run->getCount())
				{
					found = run;
					break;
				}
			}
			return found;
		}

		__forceinline hknpCompressedMeshShapeTreeDataRunData getPrimitiveData(int primitiveIndex) const
		{
			return findPrimitiveDataRun(primitiveIndex)->getValue();
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};

	hkArray<hkUint32, hkContainerHeapAllocator> m_packedVertices;
	hkArray<hkUint64, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<DataRunType, hkContainerHeapAllocator> m_primitiveDataRuns;
};

struct hknpCompressedMeshShapeTree : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpCollisionDispatchType
{
	enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

struct hknpShapeType
{
	enum Enum { CONVEX };
};

typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;
struct hknpBodyId : public hknpBodyIdBase
{
	enum Preset { INVALID_BODY_ID = 0x7fffffff };
	__forceinline hknpBodyId() {}
	__forceinline hknpBodyId(const hknpBodyIdBase& h) : hknpBodyIdBase(h) {}
	__forceinline hknpBodyId(Preset p) : hknpBodyIdBase(p) {}
	__forceinline explicit hknpBodyId(int v) : hknpBodyIdBase(v) {}
};
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;
struct hknpMaterialId : public hknpMaterialIdBase
{
	enum Preset { INVALID_MATERIAL_ID = 0xffff };
	__forceinline hknpMaterialId() {}
	__forceinline hknpMaterialId(const hknpMaterialIdBase& h) : hknpMaterialIdBase(h) {}
	__forceinline hknpMaterialId(Preset p) : hknpMaterialIdBase(p) {}
	__forceinline explicit hknpMaterialId(int v) : hknpMaterialIdBase(v) {}
};
typedef hkUint32 hknpShapeKey;

class hknpBody;
class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCompositeShape;

struct hknpShapeKeyMask : public hkBaseObject
{
	virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
	virtual bool commitChanges() = 0;
	virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
public:
	__forceinline hknpShapeKeyPath() { reset(); }
	__forceinline void reset() { m_key = 0xffffffff; m_size = 0; }

	__forceinline hknpShapeKey getKey() const { return m_key; }
	__forceinline int getSize() const { return m_size; }

	__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
	{
		return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
	}

	__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
	{
		m_key = makeKey(subKey, subKeySize);
		m_size += subKeySize;
	}

	hknpShapeKey m_key;
	int m_size;
};

struct hknpShapeQueryInfo
{
	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
	struct FilterInput
	{
		hknpQueryFilterData m_filterData;
		hkPadSpu<const hknpBody*> m_body;
		hkPadSpu<const hknpShape*> m_rootShape;
		hkPadSpu<const hknpShape*> m_parentShape;
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<const hknpShape*> m_shape;
	};

	virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
		const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
	virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body,
		const hknpShape* rootShape, hknpQueryFilterData* filterDataInOut) const;
	virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
		const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
		hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	hkUint32 m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
	hkcdRay m_ray;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		__forceinline BodyInfo() {}

		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	__forceinline hknpCollisionResult() { clear(); }

	__forceinline void clear()
	{
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
		m_hitResult = 0;
	}


	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<hkReal> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<hkUint32> m_hitResult;
};

class hknpBody
{
	public:

		__forceinline hknpBodyId getId() const { return m_id; }
		hkUint8 m_reserved00[0x60];
		hknpBodyId m_id;
};

class hknpCollisionQueryCollector
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void reset();
		virtual hkBool32 hasHit() const;
		virtual void addHit(const hknpCollisionResult& hit) = 0;

		__forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

		int m_hints;
		hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk
{
	struct LinearCastInput
	{
		__forceinline LinearCastInput(float convexRadiusA, float convexRadiusB = 0.0f, float eps = 1e-3f)
		{
			const float radiusAB = convexRadiusA + convexRadiusB;
			const float tol = radiusAB + eps;
			m_data.set(radiusAB, tol * tol, 0.0f);
		}

		hkVector4f m_from;
		hkVector4f m_direction;
		hkTransformf m_aTb;
		hkVector4f m_data;
	};

	struct RayCastInput : public LinearCastInput
	{
		__forceinline RayCastInput(float convexRadiusA, float eps = 1e-3f)
		:	LinearCastInput(convexRadiusA, 0.0f, eps)
		{
			m_aTb.setIdentity();
		}
	};

	struct RayCastOutput
	{
		hkVector4f m_normalOut;
		hkSimdFloat32 m_fractionInOut;
	};

	bool rayCast(const hkcdVertex* vertices, int numVertices, const RayCastInput& input, RayCastOutput& output);
}

class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum
	{
		IS_CONVEX_SHAPE = 1 << 0,
		IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
		IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
		IS_SPHERE_SHAPE = 1 << 8
	};

	enum ScaleMode
	{
		SCALE_SURFACE,
		SCALE_VERTICES
	};

	__forceinline void init(hknpCollisionDispatchType::Enum dispatchType)
	{
		m_properties = 0;
		m_flags.clear();
		m_numShapeKeyBits = 0;
		m_dispatchType = hkUint8(dispatchType);
		m_convexRadius = 0.0f;
		m_userData = 0;
	}
	__forceinline hknpShape(hknpCollisionDispatchType::Enum dispatchType) { init(dispatchType); }

	virtual hknpShapeType::Enum getType() const;

	hkFlags<FlagsEnum, hkUint16> m_flags;
	hkUint8 m_numShapeKeyBits;
	hkUint8 m_dispatchType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	const hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape
{
public:
	__forceinline void init(int numVertices, hkReal radius, int sizeOfBaseClass)
	{
		m_flags.orWith(IS_CONVEX_SHAPE);
		m_convexRadius = radius;
		m_vertices._setOffset(sizeOfBaseClass - 0x30);
		m_vertices._setSize(numVertices);
	}
	__forceinline hknpConvexShape(int numVertices, hkReal radius, int sizeOfBaseClass)
		: hknpShape(hknpCollisionDispatchType::CONVEX)
	{
		init(numVertices, radius, sizeOfBaseClass);
	}
	__forceinline const hkcdVertex* getVertices() const { return m_vertices.begin(); }
	__forceinline hkcdVertex* accessVertices() { return m_vertices.begin(); }
	__forceinline int getNumberOfVertices() const { return m_vertices.getSize(); }

	hkUint64 m_reserved28;
	hkRelArray<hkcdVertex> m_vertices;
	hkUint32 m_reserved34[3];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
	struct Face
	{
		hkUint16 m_firstIndex;
		hkUint8 m_numIndices;
		hkUint8 m_minHalfAngle;
	};

	__forceinline void init(int numVertices, int numFaces, int numIndices, int sizeOfBaseClass)
	{
		m_flags.orWith(IS_CONVEX_POLYTOPE_SHAPE | IS_SPHERE_SHAPE);
		const int numPlanes = HK_NEXT_MULTIPLE_OF(4, numFaces);
		const int verticesEnd = sizeOfBaseClass + numVertices * int(sizeof(hkcdVertex));
		const int planesEnd = verticesEnd + numPlanes * int(sizeof(hkVector4f));
		const int facesEnd = planesEnd + HK_NEXT_MULTIPLE_OF(4, numFaces) * int(sizeof(Face));
		m_planes._setSize(numPlanes);
		m_planes._setOffset(verticesEnd - 0x40);
		m_faces._setSize(numFaces);
		m_faces._setOffset(planesEnd - 0x44);
		m_indices._setSize(numIndices);
		m_indices._setOffset(facesEnd - 0x48);
	}

	__forceinline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, hkReal radius, int sizeOfBaseClass)
		: hknpConvexShape(numVertices, radius, sizeOfBaseClass)
	{
		init(numVertices, numFaces, numIndices, sizeOfBaseClass);
	}

	__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

	hkRelArray<hkVector4f> m_planes;
	hkRelArray<Face> m_faces;
	hkRelArray<hkUint8> m_indices;
	hkUint32 m_reserved4c;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
	__forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
	{
		hkcdVertex* vertices = accessVertices();
		hkVector4f* planes = getPlanes();
		hkVector4f plane;
		hkVector4Util::setNormalOfTriangle(plane, a, b, c);
		const hkSimdFloat32 invLength = plane.lengthInverse<3>();
		plane.setXYZ_W(plane, -plane.dot<3>(a));
		plane.mul(invLength);
		vertices[0] = a;
		vertices[1] = static_cast<const hkcdVertex&>(b);
		vertices[2] = static_cast<const hkcdVertex&>(c);
		vertices[3] = static_cast<const hkcdVertex&>(a);
		vertices[0].setInt24W(0);
		vertices[1].setInt24W(1);
		vertices[2].setInt24W(2);
		vertices[3].setInt24W(0);
		planes[0] = plane;
		planes[1].setNeg<4>(plane);
		planes[2] = plane;
		planes[3] = plane;
	}
};


template <typename Storage>
class hkBitFieldBase
{
public:
	__forceinline int getSize() const { return m_storage.m_numBits; }
	__forceinline int get(int index) const { return (m_storage.m_words[index >> 5] >> (index & 0x1f)) & 1; }

	Storage m_storage;
};

typedef hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > > hkBitField;

class hknpCompositeShape : public hknpShape
{
public:
	hkUint8 m_compositeData[0x38];
};

class hknpCompressedMeshShapeData;
class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
	const hknpCompressedMeshShapeData* m_data;
	hkBitField m_quadIsFlat;

	__forceinline hkBool32 isTrianglePartOfQuad(hknpShapeKey key) const
	{
		return m_quadIsFlat.getSize() && m_quadIsFlat.get(key >> 1);
	}
};

struct hkcdRayQueryFlags
{
	enum Enum
	{
		NO_FLAGS = 0,
		DISABLE_BACK_FACING_TRIANGLE_HITS = 1 << 0,
		DISABLE_FRONT_FACING_TRIANGLE_HITS = 1 << 1,
		ENABLE_INSIDE_HITS = 1 << 2,
		CHECK_DEGENERATE_TRIANGLES = 1 << 3
	};

	static __forceinline void isFlagSet(hkFlags<Enum, hkUint32> flags, Enum flag, hkVector4fComparison& out)
	{
		out.set(hkVector4ComparisonMask::Mask(((0 - (flags.get() & flag)) >> 4) & hkVector4ComparisonMask::MASK_XYZW));
	}
};

struct hkcdRayCastResult
{
	enum HitType
	{
		NO_HIT = 0,
		BACK_FACE_HIT = 1,
		FRONT_FACE_HIT = 2,
		INSIDE_HIT = 4
	};

	__forceinline hkcdRayCastResult() {}
	__forceinline hkcdRayCastResult(HitType value) : m_value(value) {}
	__forceinline hkcdRayCastResult(int value) : m_value(value) {}

	__forceinline hkBool32 isHit() const { return m_value; }

	hkUint32 m_value;
};

enum hkcdRayCastCapsuleHitType
{
	HK_CD_RAY_CAPSULE_NONE,
	HK_CD_RAY_CAPSULE_SPHERE0,
	HK_CD_RAY_CAPSULE_SPHERE1,
	HK_CD_RAY_CAPSULE_BODY
};

typedef hkFlags<hkcdRayQueryFlags::Enum, hkUint32> hkcdRayQueryFlagsStorage;

extern const hkSimdFloat32 hkcdRayCastTriangle_g_tolerance;

extern "C" const hkInt8 hkcdRayCastTriangle_flagsToRayResultTable[];

namespace hkcdRayCastTriangle
{
	// Q14: the named locals of this function are our choice; they are not known from the game
	template <bool SAFE, bool HANDLE_FLAGS, bool DYNAMIC_TOLERANCE>
	static __forceinline hkcdRayCastResult _rayTriangleImpl(
		const hkcdRay& ray, const hkVector4f& vA, const hkVector4f& vB, const hkVector4f& vC,
		hkcdRayQueryFlagsStorage flags, hkSimdFloat32& fractionInOut, hkVector4f& normalOut)
	{
		hkVector4f edgeAB; edgeAB.setSub(vB, vA);
		hkVector4f edgeCA; edgeCA.setSub(vA, vC);
		hkVector4f normal; normal.setCross(edgeAB, edgeCA);
		hkVector4f fromA; fromA.setSub(ray.m_origin, vA);
		hkVector4f endFromA; endFromA.setAddMul(fromA, ray.m_direction, fractionInOut);
		const hkSimdFloat32 distOrigin = fromA.dot<3>(normal);
		const hkSimdFloat32 distEnd = endFromA.dot<3>(normal);
		hkSimdFloat32 product; product.setMul(distOrigin, distEnd);
		if (product.isGreaterEqualZero())
		{
			return hkcdRayCastResult::NO_HIT;
		}

		const hkSimdFloat32 denominator = distOrigin - distEnd;
		hkSimdFloat32 fraction; fraction.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distOrigin, denominator);
		normalOut.setFlipSign(normal, distOrigin);
		hkVector4f edgeBC; edgeBC.setSub(vC, vB);
		hkVector4f crossAB; crossAB.setCross(edgeAB, ray.m_direction);
		hkVector4f crossBC; crossBC.setCross(edgeBC, ray.m_direction);
		hkVector4f crossCA; crossCA.setCross(edgeCA, ray.m_direction);
		const int side = distOrigin.lessZero().getMask<hkVector4ComparisonMask::MASK_X>() + 1;
		hkSimdFloat32 hitFraction; hitFraction.setMul(fractionInOut, fraction);
		fractionInOut = hitFraction;
		hkVector4f lengthsSquared; hkVector4Util::dot3_4vs4(edgeAB, edgeAB, edgeBC, edgeBC, edgeCA, edgeCA, ray.m_direction, ray.m_direction, lengthsSquared);
		hkVector4f twoOrigin; twoOrigin.setAdd(ray.m_origin, ray.m_origin);
		hkVector4f sumAB; sumAB.setAdd(vB, vA);
		hkVector4f midAB; midAB.setSub(twoOrigin, sumAB);
		hkVector4f sumBC; sumBC.setAdd(vC, vB);
		hkVector4f midBC; midBC.setSub(twoOrigin, sumBC);
		hkVector4f sumCA; sumCA.setAdd(vC, vA);
		hkVector4f midCA; midCA.setSub(twoOrigin, sumCA);
		hkVector4f lengths;
		hkVector4f tolerances;
		if (DYNAMIC_TOLERANCE)
		{
			lengths.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(lengthsSquared);
			hkSimdFloat32 tolerance; tolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
			tolerance.add(tolerance);
			tolerances.setMul(lengths.getW(), lengths);
			tolerances.mul(tolerance);
		}

		hkVector4f volumes; hkVector4Util::dot3_3vs3(midAB, crossAB, midBC, crossBC, midCA, crossCA, volumes);
		if (!DYNAMIC_TOLERANCE)
		{
			const int index = ((flags.get() & 3) << 4) + volumes.lessZero().getMask();
			return hkcdRayCastResult(hkcdRayCastTriangle_flagsToRayResultTable[index]);
		}

		hkVector4f negTolerances; negTolerances.setNeg<4>(tolerances);
		int hit = side >> volumes.less(negTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hit |= side >> volumes.greater(tolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hit = hit & (flags.get() ^ 3) & side;

		if (!flags.anyIsSet(hkcdRayQueryFlags::CHECK_DEGENERATE_TRIANGLES))
		{
			return hit;
		}
		{
			const hkSimdFloat32 maxLength = lengths.horizontalMax<3>();
			const hkSimdFloat32 area = normal.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			if ((maxLength * maxLength) < (area * (hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>())))
			{
				return hit;
			}
			{
				hkVector4f invLengths; hkVector4Util::dot3_3vs3(crossAB, crossAB, crossBC, crossBC, crossCA, crossCA, invLengths);
				invLengths.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(invLengths);
				hkVector4f unitAB; unitAB.setMul(invLengths.getComponent<0>(), crossAB);
				hkVector4f unitBC; unitBC.setMul(invLengths.getComponent<1>(), crossBC);
				hkVector4f unitCA; unitCA.setMul(invLengths.getComponent<2>(), crossCA);
				hkVector4f planeA; planeA.setAdd(unitCA, unitAB);
				hkVector4f planeB; planeB.setAdd(unitBC, unitAB);
				hkVector4f planeC; planeC.setAdd(unitCA, unitBC);
				hkVector4f planeLengths; hkVector4Util::dot3_4vs4(planeA, planeA, planeB, planeB, planeC, planeC, ray.m_direction, ray.m_direction, planeLengths);
				hkVector4f originA; originA.setSub(ray.m_origin, vA);
				hkVector4f originB; originB.setSub(ray.m_origin, vB);
				hkVector4f originC; originC.setSub(ray.m_origin, vC);
				hkVector4f planeRoots; planeRoots.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(planeLengths);
				hkSimdFloat32 planeTolerance; planeTolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_2>() * hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
				hkVector4f distances; hkVector4Util::dot3_3vs3(originA, planeA, originB, planeB, originC, planeC, distances);
				hkVector4f planeTolerances; planeTolerances.setMul(planeTolerance, planeRoots);
				distances.setFlipSign(distances, distOrigin);
				if (distances.greater(planeTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>())
				{
					return hkcdRayCastResult::NO_HIT;
				}
			}
		}
		return hit;
	}
}

// Q14: the named locals of this function are our choice; they are not known from the game
static __forceinline hkcdRayCastResult hkcdRayCastSphere(
	const hkcdRay& ray,
	hkVector4fParameter spherePosAndRadius,
	hkSimdFloat32* __restrict hitFractionInOut,
	hkVector4f* __restrict normalOut,
	hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);

	const hkVector4f dir = ray.m_direction;
	hkVector4f rayToSphere; rayToSphere.setSub(ray.m_origin, spherePosAndRadius);
	hkSimdFloat32 offset = -dir.dot<3>(rayToSphere);

	hkSimdFloat32 a = dir.lengthSquared<3>();
	hkSimdFloat32 r; r = spherePosAndRadius.getComponent<3>();
	hkSimdFloat32 r2; r2.setMul(r, r);

	hkSimdFloat32 projFrac; projFrac.setDiv<HK_ACC_23_BIT, HK_DIV_SET_MAX>(offset, a);
	hkVector4f projectedVector; projectedVector.setMul(dir, projFrac);

	hkVector4f cr; cr.setAdd(projectedVector, rayToSphere);
	hkSimdFloat32 c; c.setSub(cr.lengthSquared<3>(), r2);

	hkSimdFloat32 d; d.setMul(-a, c);
	if (d.isLessZero())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkSimdFloat32 dsqrt = d.sqrt();
	hkSimdFloat32 t0; t0.setAdd(-dsqrt, offset);
	hkSimdFloat32 t1; t1.setAdd(dsqrt, offset);

	hkVector4fComparison isInside = t0.lessZero();
	hkVector4fComparison isInsideHit; isInsideHit.setAnd(isInside, insideHits);

	hkSimdFloat32 t; t.setSelect(isInsideHit, t1, t0);

	if (t.isLessZero() | t.isGreaterEqual(a * (*hitFractionInOut)))
	{
		return hkcdRayCastResult::NO_HIT;
	}

	t.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(t, a);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, t);
	hkVector4f n; n.setSub(hitPoint, spherePosAndRadius);
	n.normalizeWithLength<3>();

	*hitFractionInOut = t;
	*normalOut = n;
	int isInsideHitMask = isInsideHit.getMask();

	return hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | (isInsideHitMask & hkcdRayCastResult::INSIDE_HIT));
}

static __forceinline hkSimdFloat32 hkcdPointSegmentDistanceSquared(hkVector4fParameter point, hkVector4fParameter lineStart, hkVector4fParameter lineEnd, hkVector4f* projectionOut)
{
	hkVector4f delta; delta.setSub(lineStart, lineEnd);
	hkVector4f origin; origin.setSub(lineStart, point);
	hkSimdFloat32 fraction; fraction.setDiv(delta.dot<3>(origin), delta.lengthSquared<3>());
	fraction.setClampedZeroOne(fraction);
	hkVector4f projection; projection.setSubMul(origin, delta, fraction);
	const hkSimdFloat32 distanceSquared = projection.lengthSquared<3>();
	if (projectionOut)
	{
		hkVector4f closest; closest.setAdd(point, projection);
		projectionOut->setXYZ_W(closest, fraction);
	}
	return distanceSquared;
}

static __forceinline hkUint32 hkcdClosestPointLineLine(const hkVector4f& A, const hkVector4f& dA, const hkVector4f& B, const hkVector4f& dB, hkSimdFloat32& tOut, hkSimdFloat32& uOut)
{
	hkVector4f d12; d12.setSub(B, A);
	const hkSimdFloat32 R = dA.dot<3>(dB);
	const hkSimdFloat32 S1 = dA.dot<3>(d12);
	const hkSimdFloat32 S2 = dB.dot<3>(d12);
	const hkSimdFloat32 D1 = dA.lengthSquared<3>();
	const hkSimdFloat32 D2 = dB.lengthSquared<3>();
	hkSimdFloat32 numerator; numerator.setSub(S1 * D2, S2 * R);
	const hkSimdFloat32 denom = D1 * D2 - R * R;
	hkSimdFloat32 epsilon; epsilon.setMul(D1 * D2 + R * R, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() * hkSimdFloat32::getConstant<HK_QUADREAL_8>());
	hkVector4fComparison mask = denom.greater(epsilon);
	tOut.setDiv(numerator, denom);
	tOut.setSelect(mask, tOut, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	uOut.setDiv(tOut * R - S2, D2);
	return mask.getMask();
}

static __forceinline void hkcdClosestPointsLineLine(const hkVector4f& A, const hkVector4f& dA, const hkVector4f& B, const hkVector4f& dB,
	hkSimdFloat32& distanceSquaredOut, hkSimdFloat32& tOut, hkSimdFloat32& uOut)
{
	hkcdClosestPointLineLine(A, dA, B, dB, tOut, uOut);
	hkVector4f p; p.setAddMul(A, dA, tOut);
	hkVector4f q; q.setAddMul(B, dB, uOut);
	hkVector4f between; between.setSub(p, q);
	distanceSquaredOut = between.lengthSquared<3>();
}

static __forceinline void hkcdSafeNormalizeWithLength(hkVector4f& v, hkSimdFloat32& lengthOut)
{
	const hkVector4fComparison hasLength = v.lengthSquared<3>().greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
	lengthOut = v.normalizeWithLength<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
	lengthOut.zeroIfFalse(hasLength);
	v.zeroIfFalse(hasLength);
}

// src: PC_PDB_2019 0x1415e7870
// Q14: the named locals of this function are our choice; they are not known from the game
static __forceinline hkcdRayCastResult hkcdRayCastCapsule(const hkcdRay& rayIn, const hkVector4f& v0, const hkVector4f& v1, const hkSimdFloat32& radius,
	hkSimdFloat32* __restrict fractionInOut, hkVector4f* __restrict normalOut, hkcdRayCastCapsuleHitType* __restrict hitTypeOut, hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);
	hkcdRay ray = rayIn;
	const hkVector4f& dA = ray.m_direction;
	if (dA.equalZero().allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axis; axis.setSub(v1, v0);
	hkSimdFloat32 fractionMax = *fractionInOut;
	hkSimdFloat32 radiusSquared; radiusSquared.setMul(radius, radius);
	hkVector4fComparison isFlipped; isFlipped.set<hkVector4ComparisonMask::MASK_NONE>();
	hkSimdFloat32 tailFraction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
	hkcdRayCastResult result(hkcdRayCastResult::FRONT_FACE_HIT);

	const hkSimdFloat32 startDistance = hkcdPointSegmentDistanceSquared(ray.m_origin, v0, v1, 0);
	if (startDistance.less(radiusSquared).allAreSet())
	{
		result = hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | hkcdRayCastResult::INSIDE_HIT);
		if (!insideHits.allAreSet())
		{
			return hkcdRayCastResult::NO_HIT;
		}

		const hkSimdFloat32 rayFraction = *fractionInOut;
		hkVector4f end; end.setAddMul(ray.m_origin, dA, rayFraction);
		const hkSimdFloat32 endDistance = hkcdPointSegmentDistanceSquared(end, v0, v1, 0);
		isFlipped.set<hkVector4ComparisonMask::MASK_XYZW>();
		const hkSimdFloat32 rayLength = ray.m_direction.length<3>();
		hkSimdFloat32 capsuleLength = axis.length<3>() + radius * hkSimdFloat32::getConstant<HK_QUADREAL_4>();
		hkSimdFloat32 segmentLength; segmentLength.setMul(rayFraction, rayLength);
		hkSimdFloat32 tail; tail.setMin(capsuleLength, segmentLength);
		tailFraction.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(tail, rayLength);
		ray.m_direction.setMul(tailFraction, rayIn.m_direction);
		ray.m_direction.setNeg<3>(dA);
		ray.m_origin.setSub(rayIn.m_origin, ray.m_direction);
		fractionMax = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
		if (endDistance.isLess(radiusSquared))
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	hkSimdFloat32 distanceSquared, rayParam, axisParam;
	hkcdClosestPointsLineLine(ray.m_origin, dA, v0, axis, distanceSquared, rayParam, axisParam);
	if (distanceSquared.isGreater(radius * radius))
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axisDir = axis;
	hkSimdFloat32 axisLength;
	hkcdSafeNormalizeWithLength(axisDir, axisLength);

	hkSimdFloat32 component = dA.dot<3>(axisDir);
	hkVector4f perpendicular; perpendicular.setAddMul(dA, axisDir, -component);
	const hkSimdFloat32 perpendicularSquared = perpendicular.lengthSquared<3>();
	const hkVector4fComparison isParallel = perpendicularSquared.equalZero();
	hkSimdFloat32 halfChordSquared; halfChordSquared.setDiv(radiusSquared - distanceSquared, perpendicularSquared);
	hkSimdFloat32 nearest; nearest.setSub(rayParam, halfChordSquared.sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>());
	hkSimdFloat32 fraction; fraction.setSelect(isParallel, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(), nearest);
	if (fraction.isGreaterEqual(fractionMax))
	{
		return hkcdRayCastResult::NO_HIT;
	}

	const hkSimdFloat32 v0Projection = v0.dot<3>(axisDir);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, fraction);
	const hkSimdFloat32 hitProjection = axisDir.dot<3>(hitPoint);
	hkSimdFloat32 height; height.setSub(hitProjection, v0Projection);
	if (fraction.isGreaterEqualZero() && height.isGreaterZero() && height.isLess(axisLength))
	{
		const hkSimdFloat32 axisFraction = height / axisLength;
		hkVector4f axisPoint; axisPoint.setInterpolate(v0, v1, axisFraction);
		hkVector4f normal; normal.setSub(hitPoint, axisPoint);
		normal.normalize<3>();
		*normalOut = normal;
		fractionInOut->setSelect(isFlipped, (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - fraction) * tailFraction, fraction);
		*hitTypeOut = HK_CD_RAY_CAPSULE_BODY;
		return result;
	}

	{
		hkSimdFloat32 originHeight; originHeight.setSub(ray.m_origin.dot<3>(axisDir), v0Projection);
		const hkSimdFloat32 axisFraction = originHeight / axisLength;
		hkVector4f axisPoint; axisPoint.setInterpolate(v0, v1, axisFraction);
		hkVector4f toOrigin; toOrigin.setSub(ray.m_origin, axisPoint);
		if (fraction.isLessZero() && toOrigin.lengthSquared<3>().isGreater(radius * radius))
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	const hkVector4fComparison isFirst = height.lessEqualZero();
	hkVector4f center; center.setSelect(isFirst, v0, v1);
	hkVector4f sphere; sphere.setXYZ_W(center, radius);
	if (hkcdRayCastSphere(ray, sphere, &fractionMax, normalOut, hkcdRayQueryFlags::NO_FLAGS).isHit())
	{
		*hitTypeOut = isFirst.anyIsSet() ? HK_CD_RAY_CAPSULE_SPHERE0 : HK_CD_RAY_CAPSULE_SPHERE1;
		fractionInOut->setSelect(isFlipped, (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - fractionMax) * tailFraction, fractionMax);
		return result;
	}
	return hkcdRayCastResult::NO_HIT;
}

namespace hknpCompressedMeshShapeInternals
{
struct KeyMask;

struct BaseUnaryQuery : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery
{
	typedef hkcdStaticMeshTreeBase::Primitive Primitive;

	enum { CUSTOM_SPHERE = 0, CUSTOM_CAPSULE = 1, CUSTOM_CONVEX = 2 };

	int m_bitsShift;
	const KeyMask* m_mask;

	__forceinline bool filterPrimitiveKey(const hknpShapeKeyMask* mask, hknpShapeKey primitiveKey) const
	{
		return !mask || mask->isShapeKeyEnabled(primitiveKey << m_bitsShift);
	}

	__forceinline int prepareSimdTreeLeaf(unsigned int key, hkAabb* aabbOut)
	{
		const int sectionIndex = key >> 8;
		const int primitiveIndex = (key >> 1) & 0x7f;
		m_decoder.setSection(sectionIndex, true);
		if (aabbOut)
		{
			if (m_decoder.getPrimitiveType(primitiveIndex) == Primitive::CUSTOM)
			{
				m_decoder.getPrimitiveAabb(primitiveIndex, *aabbOut);
			}
			else
			{
				aabbOut->setEmpty();
			}
		}
		return primitiveIndex;
	}
};

struct RayCastQueryBase : public BaseUnaryQuery
{
	hknpCollisionQueryContext* m_queryContext;
	const hknpRayCastQuery* m_query;
	const hknpCompressedMeshShape* m_targetShape;
	const hknpShapeTagCodec* m_shapeTagCodec;
	const hknpShapeQueryInfo* m_targetShapeInfo;
	const hknpQueryFilterData* m_targetShapeFilterData;
	hknpCollisionQueryCollector* m_collector;
	hkcdRayQueryFlagsStorage m_queryFlags;

	__forceinline hkSimdFloat32 getFraction() const { return m_collector->getEarlyOutThreshold(); }
};

template <int MODE>
struct RayCastQuery : public RayCastQueryBase
{
	__forceinline hkUint32 processLeaf(int primitiveIndex, const hkAabb& leafAabb, const hkcdRay& ray);
	hkUint32 processSimdTreeLeaf(unsigned int key, const hkcdRay& ray);
};
} // namespace hknpCompressedMeshShapeInternals

template <int MODE>
__forceinline hkUint32 hknpCompressedMeshShapeInternals::RayCastQuery<MODE>::processLeaf(int primitiveIndex, const hkAabb& leafAabb, const hkcdRay&)
{
	const Primitive::Type type = m_decoder.getPrimitiveType(primitiveIndex);
	if (type == Primitive::INVALID)
	{
		return 1;
	}

	hkVector4f quadVertices[4];
	hkVector4f normal; normal.setZero();
	int numTriangles = 1;
	for (int i = 0; i < numTriangles; i++)
	{
		const hknpShape* shape = 0;
		hkcdRayCastResult hitResult = hkcdRayCastResult::NO_HIT;
		hkSimdFloat32 fraction = getFraction();
		if (type != Primitive::CUSTOM)
		{
			if (i == 0)
			{
				numTriangles = type;
				m_decoder.decodePrimitive(primitiveIndex, quadVertices);
			}
			hitResult = hkcdRayCastTriangle::_rayTriangleImpl<true, true, true>(
				m_query->m_ray, quadVertices[0], quadVertices[i + 1], quadVertices[i + 2], m_queryFlags, fraction, normal);
			if (!hitResult.isHit())
			{
				continue;
			}
			shape = m_queryContext->m_targetTriangle;
		}

		const hknpShapeKey key = m_decoder.getPrimitiveKey(primitiveIndex, i);
		if (!filterPrimitiveKey(m_targetShapeInfo->m_shapeKeyMask.val(), key))
		{
			continue;
		}

		const hknpShapeKey shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(key, m_decoder.m_mesh->m_bitsPerKey);
		hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
		if (m_queryContext->m_shapeTagCodec)
		{
			const hkUint16 shapeTag = m_decoder.getPrimitiveData(primitiveIndex);
			if (type != Primitive::CUSTOM)
			{
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->_setVertices(quadVertices[0], quadVertices[i + 1], quadVertices[i + 2]);
				triangle->m_convexRadius = m_targetShape->m_convexRadius;
			}
			m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::RAY_CAST, m_targetShapeInfo->m_body,
				m_targetShapeInfo->m_rootShape, m_targetShape, shapeKey, shape, &targetChildShapeFilterData);

			if (m_query->m_filter)
			{
				hknpCollisionFilter::FilterInput shapeFilterInputA;
				shapeFilterInputA.m_filterData = m_query->m_filterData;
				shapeFilterInputA.m_body = 0;
				shapeFilterInputA.m_rootShape = 0;
				shapeFilterInputA.m_parentShape = 0;
				shapeFilterInputA.m_shapeKey = 0xffffffff;
				shapeFilterInputA.m_shape = 0;

				hknpCollisionFilter::FilterInput shapeFilterInputB;
				shapeFilterInputB.m_filterData = targetChildShapeFilterData;
				shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
				shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
				shapeFilterInputB.m_parentShape = m_targetShape;
				shapeFilterInputB.m_shapeKey = shapeKey;
				shapeFilterInputB.m_shape = shape;

				if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA, shapeFilterInputB))
				{
					continue;
				}
			}
		}

		if (type == Primitive::CUSTOM)
		{
			hkcdVertex vertices[112];
			hkReal convexRadius;
			if (m_decoder.getCustomPrimitiveNumTags(primitiveIndex) > 0)
			{
				convexRadius = reinterpret_cast<const hkHalf&>(m_decoder.getCustomPrimitiveTag(primitiveIndex, 0)).getReal();
			}
			else
			{
				convexRadius = m_targetShape->m_convexRadius;
			}

			const int numVertices = m_decoder.getCustomPrimitiveVertices(primitiveIndex, leafAabb, vertices, 112);
			switch (m_decoder.getCustomPrimitiveType(primitiveIndex))
			{
				case CUSTOM_SPHERE:
				{
					hkVector4f sphere = vertices[0];
					sphere.setW(hkSimdFloat32::fromFloat(convexRadius));
					hitResult = hkcdRayCastSphere(m_query->m_ray, sphere, &fraction, &normal, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
				}
				break;

				case CUSTOM_CAPSULE:
				{
					hkSimdFloat32 simdRadius = hkSimdFloat32::fromFloat(convexRadius);
					hkcdRayCastCapsuleHitType hitType;
					hitResult = hkcdRayCastCapsule(m_query->m_ray, vertices[0], vertices[1], simdRadius, &fraction, &normal, &hitType, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
				}
				break;

				case CUSTOM_CONVEX:
				{
					for (int j = 0; j < numVertices; ++j)
					{
						vertices[j].setInt24W(j);
					}
					for (int j = numVertices; j & 3; ++j)
					{
						vertices[j] = vertices[j - 1];
					}
					hkcdGsk::RayCastInput input(convexRadius);
					input.m_from = m_query->m_ray.m_origin;
					input.m_direction.setMul(fraction, m_query->m_ray.m_direction);
					hkcdGsk::RayCastOutput output;
					output.m_fractionInOut = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
					if (hkcdGsk::rayCast(vertices, numVertices, input, output))
					{
						normal = output.m_normalOut;
						fraction.mul(output.m_fractionInOut);
						hitResult = hkcdRayCastResult::FRONT_FACE_HIT;
					}
					else
					{
						return 1;
					}
				}
				break;

				default:
					return 1;
			}
		}

		if (fraction.isLessEqual(getFraction()))
		{
			normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
			const hkcdRay& queryRay2 = m_query->m_ray;
			hkVector4f offset; offset.setMul(queryRay2.m_direction, fraction);
			hkVector4f position; position.setAdd(offset, queryRay2.m_origin);

			hknpCollisionResult result;
			result.m_queryType = hknpCollisionQueryType::RAY_CAST;
			result.m_normal._setRotatedDir(m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
			result.m_position._setTransformedPos(*m_targetShapeInfo->m_shapeToWorld, position);
			result.m_queryBodyInfo.m_shapeMaterialId = m_query->m_filterData.m_materialId;
			result.m_queryBodyInfo.m_shapeCollisionFilterInfo = m_query->m_filterData.m_collisionFilterInfo;
			result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
			result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body ? m_targetShapeInfo->m_body->getId() : hknpBodyId::invalid();
			result.m_hitBodyInfo.m_shapeKey = shapeKey;
			result.m_hitBodyInfo.m_shapeMaterialId = targetChildShapeFilterData.m_materialId;
			result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetChildShapeFilterData.m_collisionFilterInfo;
			result.m_hitBodyInfo.m_shapeUserData = targetChildShapeFilterData.m_userData;
			result.m_hitResult = hitResult.m_value;
			fraction.store<1>(&result.m_fraction.ref());
			m_collector->addHit(result);
		}
	}

	if (MODE)
	{
		return !m_collector->hasHit();
	}
	return 1;
}

// src: PC_PDB_2019 0x1415fce10
template <int MODE>
hkUint32 hknpCompressedMeshShapeInternals::RayCastQuery<MODE>::processSimdTreeLeaf(unsigned int key, const hkcdRay& ray)
{
	hkAabb leafAabb;
	const int primitiveIndex = prepareSimdTreeLeaf(key, &leafAabb);
	processLeaf(primitiveIndex, leafAabb, ray);
	return 0;
}

template hkUint32 hknpCompressedMeshShapeInternals::RayCastQuery<0>::processSimdTreeLeaf(unsigned int, const hkcdRay&);
