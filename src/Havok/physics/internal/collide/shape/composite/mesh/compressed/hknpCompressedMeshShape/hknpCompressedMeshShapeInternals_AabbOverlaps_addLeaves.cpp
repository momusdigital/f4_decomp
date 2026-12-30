#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "hkPlanarPrelude.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "shared/hknpCollisionQueryContext.h"
#include "types/hkRefCountedProperties.h"

// Havok 2014.1 compressed mesh shape AABB query (hknpCompressedMeshShape.cpp): every primitive of a section whose
// box overlaps the query AABB is reported, after the shape key mask and the collision filter, either as a key in an
// hkArray or as a full hit to a collector.

typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
	public:

		hkUint8 m_pad0[0x60];
		hknpBodyId m_id;
};

typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

// Masks of the first N bits of a shape key path.
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

class hknpShape;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline hknpShapeKeyPath(const hknpShapeKeyPath& other) : m_key(other.m_key), m_size(other.m_size) {}

		__forceinline hknpShapeKey getKey() const { return m_key; }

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

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;


struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : public hknpCollisionQuery
{
	hkAabb m_aabb;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		__forceinline BodyInfo() { clear(); }

		__forceinline void clear()
		{
			m_bodyId = hknpBodyId::invalid();
			m_shapeKey = 0xffffffff;
			m_shapeMaterialId = hknpMaterialId::invalid();
			m_shapeCollisionFilterInfo = 0;
			m_shapeUserData = 0;
		}

		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hknpShapeKey m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	__forceinline hknpCollisionResult() { clear(); }

	__forceinline void clear()
	{
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.clear();
		m_hitBodyInfo.clear();
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_hitResult = 0;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<float> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	int m_hitResult;
};

class hknpCollisionQueryCollector
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void vf01();
		virtual void reset() = 0;
		virtual void addHit(const hknpCollisionResult& hit) = 0;
};

// Shared hit reporting of the AABB queries (hknpAabbQueryUtil).
struct hknpAabbQueryUtil
{
	static __forceinline hknpBodyId getBodyId(const hknpBody* body)
	{
		return body ? body->m_id : hknpBodyId::invalid();
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpBody* __restrict targetBody,
		hkUint32 shapeKey, hkArray<hkUint32, hkContainerHeapAllocator>* hits)
	{
		hits->pushBack(shapeKey);
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpBody* __restrict targetBody,
		hkUint32 shapeKey, hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult hit;
		hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
		hit.m_queryBodyInfo.m_bodyId = getBodyId(queryBody);
		hit.m_hitBodyInfo.m_bodyId = getBodyId(targetBody);
		hit.m_hitBodyInfo.m_shapeKey = shapeKey;
		collector->addHit(hit);
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpQueryFilterData& queryFilterData,
		const hknpBody* __restrict targetBody, hkUint32 shapeKey, const hknpQueryFilterData& targetFilterData,
		hkArray<hkUint32, hkContainerHeapAllocator>* hits)
	{
		hits->pushBack(shapeKey);
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpQueryFilterData& queryFilterData,
		const hknpBody* __restrict targetBody, hkUint32 shapeKey, const hknpQueryFilterData& targetFilterData,
		hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult hit;
		hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
		hit.m_queryBodyInfo.m_bodyId = getBodyId(queryBody);
		hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
		hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
		hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
		hit.m_hitBodyInfo.m_bodyId = getBodyId(targetBody);
		hit.m_hitBodyInfo.m_shapeKey = shapeKey;
		hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
		hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
		hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
		collector->addHit(hit);
	}
};

class hknpShape : public hkReferencedObject
{
	public:

		hkUint16 m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		float m_convexRadius;
		hkUint64 m_userData;
		const hkRefCountedProperties* m_properties;
};

// A bit per element: words, then the number of bits.
class hkBitField
{
	public:

		__forceinline int getSize() const { return m_numBits; }
		__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

		hkArray<hkUint32> m_words;
		int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
		hkBitField m_quadIsFlat;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

// The nibble mask {15, 15, 15, 0} of the compressed AABB codecs.
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 3 bytes: 4 bits per side and axis relative to the parent, on a quadratic scale.
	struct Aabb3BytesCodec
	{
		// The packed nibbles widened to one int per axis.
		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		// The child's offsets from the parent's box: squared nibbles scaled by the parent's extent / 226.
		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, hkcdStaticTree_Codec3Axis_v_mask);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}

		hkUint8 m_xyz[3];
	};

	// 3-byte AABB plus 8 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb4BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_data & 1) == 0; }

		__forceinline int getLeafData() const { return m_data >> 1; }

		__forceinline int getChildOffset() const { return m_data & 0xfe; }

		hkUint8 m_data;
	};

	// 3-byte AABB plus 16 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb5BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline int getLeafData() const { return (m_hiData << 8) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 8) | m_loData; }

		hkUint8 m_hiData;
		hkUint8 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis4 : public hkcdCompressedAabbCodecs::Aabb4BytesCodec
	{
	};

	struct Codec3Axis5 : public hkcdCompressedAabbCodecs::Aabb5BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
	{
	};

	class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		enum { IS_TWO_LEVEL = 0 };

		// A stacked node: its box and index.
		struct Slot
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		// A node being visited: its box, index and address.
		struct NodeContext : public Slot
		{
			const Node* m_node;
		};

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_node = this->m_nodes.begin();
			context.m_index = 0;
			context.m_aabb = this->m_domain;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getChildOffset();
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			children[0].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			children[0].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			children[1].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
			children[1].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
		}

		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = &this->m_nodes[slot.m_index];
			context.m_aabb = slot.m_aabb;
		}
	};
}

namespace hkcdTreeQueriesStacks
{
	// A traversal stack on hkLocalArray storage.
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const T& value = m_stack.back();
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	// A packed run: offset in the upper 24 bits, count in the lower 8.
	struct Interval
	{
		__forceinline hkUint32 getOffset() const { return m_data >> 8; }
		__forceinline hkUint32 getCount() const { return m_data & 0xff; }

		hkUint32 m_data;
	};

	// A primitive: four vertex indices; a custom primitive keeps the index of its header in m_indices[0].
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

	// Dequantization of a vertex: offset + integer coordinates * scale.
	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	// One section: a small tree of primitives with its own vertex codec.
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		hkFloat32 m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		Interval m_sharedVertices;
		Interval m_primitives;
		Interval m_dataRuns;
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
	hkArray<Section> m_sections;
	hkArray<Primitive> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
	enum { IS_TWO_LEVEL = 1 };

	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun> m_primitiveDataRuns;
};

class hknpCompressedMeshShapeKeyMask;

namespace hknpCompressedMeshShapeInternals
{
	// Decoding state shared by the single-shape queries: the current section, its vertex decoders and data.
	struct BaseUnaryQuery
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;

		// The data run (shape tag) of a primitive: binary search down to a few runs, then a linear scan.
		__forceinline const hknpCompressedMeshShapeTreeDataRun* getPrimitiveData(int primitiveIndex) const
		{
			const hknpCompressedMeshShapeTreeDataRun* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRun* found = 0;
			int lo = 0;
			int hi = m_section->m_dataRuns.getCount() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = primitiveIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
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
			const hknpCompressedMeshShapeTreeDataRun* run = &runs[lo];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->m_index;
				if (offset >= 0 && offset < run->m_count)
				{
					found = run;
					break;
				}
			}
			return found;
		}

		// Selects the section a leaf belongs to and the decoding data of that section.
		__forceinline void setSection(int sectionIndex)
		{
			m_section = &m_mesh->m_sections[sectionIndex];
			m_nodeSectionIndex = sectionIndex;
			m_sectionIndex = sectionIndex;
			const hkcdStaticMeshTreeBase::Section& section = *m_section;
			m_packedVertices = m_mesh->m_packedVertices.begin() + section.m_firstPackedVertex;
			m_sharedVertices = &m_mesh->m_sharedVertices[section.m_page << 16];
			m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + section.m_sharedVertices.getOffset();
			m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + section.m_dataRuns.getOffset();
			m_firstSharedIndex = section.m_sharedVertices.getCount();
			m_primitives = m_mesh->m_primitives.begin() + section.m_primitives.getOffset();
			m_decoder.m_offset.load<4, HK_IO_NATIVE_ALIGNED>(&section.m_codecParms[0]);
			m_decoder.m_scale.load<3, HK_IO_NATIVE_ALIGNED>(&section.m_codecParms[3]);
			m_decoder.m_scale.zeroComponent<3>();
			m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getCount();
		}

		hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
		hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];
		int m_keyShift;
		const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
	};

	__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
	{
		return body ? body->m_id : hknpBodyId::invalid();
	}

	// Adds one hit to the query's output: a shape-key array keeps only the key.
	__forceinline void addHit(hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits, const hknpCollisionResult& hit)
	{
		hits->pushBack(hit.m_hitBodyInfo.m_shapeKey);
	}

	__forceinline void addHit(hknpCollisionQueryCollector* collector, const hknpCollisionResult& hit)
	{
		collector->addHit(hit);
	}

	// Collects the primitives of a section that overlap an AABB.
	template <typename RESULT>
	struct AabbOverlaps : public BaseUnaryQuery
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves);

		__forceinline hkUint32 processLeaf(int primitiveIndex)
		{
			const Primitive::Type type = m_primitives[primitiveIndex].getType();
			if (type == Primitive::INVALID)
			{
				return 1;
			}

			hknpShapeKey key = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1);
			int numShapes = 1;
			if (type == Primitive::QUAD && (!m_shape->m_quadIsFlat.getSize() || !m_shape->m_quadIsFlat.get(key >> 1)))
			{
				numShapes = 2;
			}

			for (int i = 0; i < numShapes; ++i, ++key)
			{
				if (m_targetShapeInfo->m_shapeKeyMask && !m_targetShapeInfo->m_shapeKeyMask->isShapeKeyEnabled(key << m_keyShift))
				{
					continue;
				}

				const hknpShapeKey shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(key, m_mesh->m_bitsPerKey);

				if (m_queryContext->m_shapeTagCodec)
				{
					const hkUint16 shapeTag = getPrimitiveData(primitiveIndex)->m_value;
					hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
					m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
						m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

					if (m_query->m_filter)
					{
						hknpCollisionFilter::FilterInput queryInput;
						queryInput.m_filterData = m_query->m_filterData;
						queryInput.m_body = m_queryShapeInfo->m_body;
						queryInput.m_rootShape = m_queryShapeInfo->m_rootShape;
						queryInput.m_parentShape = m_queryShapeInfo->m_parentShape;
						queryInput.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
						queryInput.m_shape = 0;

						hknpCollisionFilter::FilterInput targetInput;
						targetInput.m_filterData = targetShapeFilterData;
						targetInput.m_body = m_targetShapeInfo->m_body;
						targetInput.m_rootShape = m_targetShapeInfo->m_rootShape;
						targetInput.m_parentShape = m_shape;
						targetInput.m_shapeKey = shapeKey;
						targetInput.m_shape = 0;

						if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
						{
							continue;
						}
					}

					addHit(m_result, shapeKey, targetShapeFilterData);
				}
				else
				{
					addHit(m_result, shapeKey);
				}
			}
			return 1;
		}

		// Reports one overlapping primitive to the query's output.
		__forceinline void addHit(RESULT* result, hknpShapeKey shapeKey, const hknpQueryFilterData& targetShapeFilterData)
		{
			hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_query->m_filterData, m_targetShapeInfo->m_body, shapeKey,
				targetShapeFilterData, result);
		}

		__forceinline void addHit(RESULT* result, hknpShapeKey shapeKey)
		{
			hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, result);
		}

		__forceinline hkUint32 processLeaf(const NodeContext& leaf) { return processLeaf(leaf.m_node->getLeafData()); }

		__forceinline hkUint32 processLeafNmp(const NodeContext& leaf, hkAabb* nmp) { return processLeaf(leaf); }

		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_shape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		RESULT* m_result;
	};

	template <typename RESULT>
	void AabbOverlaps<RESULT>::addLeaves(const hkUint32* leaves, int numLeaves)
	{
		for (int i = 0; i < numLeaves; ++i)
		{
			const hkUint32 leaf = leaves[i];
			const int sectionIndex = leaf >> 8;
			const int primitiveIndex = (leaf >> 1) & 0x7f;
			if (sectionIndex != m_sectionIndex || m_nodeSectionIndex != sectionIndex)
			{
				setSection(sectionIndex);
			}
			processLeaf(primitiveIndex);
		}
	}
}

typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > hkAabbOverlapsArrayQuery;
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> hkAabbOverlapsCollectorQuery;

// src: PC_PDB_2019 0x1415dbaf0
template void hkAabbOverlapsArrayQuery::addLeaves(const hkUint32* leaves, int numLeaves);
