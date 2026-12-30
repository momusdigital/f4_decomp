// Functions of Havok/physics/physics/collide/narrowphase/detector/signeddistancefield/hknpSignedDistanceFieldCollisionDetector in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"
#include <type_traits>
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpMaterialIdBaseDiscriminant.h"

// @f4 0x141788830  Havok/physics/physics/collide/narrowphase/detector/signeddistancefield/hknpSignedDistanceFieldCollisionDetector.cpp:110
namespace ns_hknpCachedVertexReader_consumeRemaining {
// src: PC_PDB_2019 (class name)
class hkBlockStreamBase {
public:
    // src: PC_PDB_2019 (class name)
    class Consumer {
    public:
        const void* consume(int size)  // src: reasoned name
        {
            int numElementsLeft = m_numElementsToReadInThisBlock - 1;
            const void* next = static_cast<const char*>(m_currentByteLocation) + size;
            m_numElementsToReadInThisBlock = numElementsLeft;
            if (numElementsLeft > 0) {
                m_currentByteLocation = next;
                return next;
            }
            return freeAndAdvanceToNewBlock();
        }

    protected:
        // src: PC_PDB_2019 0x14175e8e0
        const void* freeAndAdvanceToNewBlock();

    public:
        uint64_t unk00;
        const void* m_currentByteLocation;     // src: reasoned name
        uint32_t unk10;
        int32_t m_numElementsToReadInThisBlock;  // src: reasoned name
    };
};


// src: PC_PDB_2019 (class name)
struct hknpBody {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t m_flags_m_storage;
    uint32_t m_collisionFilterInfo;  // src: reasoned name
    uint64_t m_shape;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint16_t m_materialId;  // src: reasoned name
    uint16_t unk72;
    uint32_t unk74;
    uint64_t unk78;
    uint64_t m_motionToBodyRotation_m_vec;
    uint64_t m_userData;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
struct hknpMaterial {
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_surfaceVelocity;
    uint64_t unk38;
    uint64_t m_userData;
    uint64_t unk48;
};

// src: PC_PDB_2019 (class name)
class hknpShape;

// src: PC_PDB_2019 (class name)
struct hknpCdBodyBase {
    const hknpBody* m_body;  // src: reasoned name
    uint64_t m_quality;
    uint64_t m_motion;
    const hknpShape* m_leafShape;     // src: reasoned name
    const hknpMaterial* m_material;  // src: reasoned name
    uint32_t m_shapeKey;             // src: reasoned name
};

// src: PC_PDB_2019 (class name)
struct hknpCdBody : public hknpCdBodyBase {
};

// The body properties a shape tag is decoded against.  src: reasoned name
struct ShapeTagContext {
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

// The shape tag codec of the world.  src: reasoned name
class hknpShapeTagCodec {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void overrideInitialFilterData(int type, const hknpBody* body, const hknpShape* shape, ShapeTagContext* context);
    virtual void decode(uint16_t shapeTag, int type, const hknpBody* body, const hknpShape* shape, const hknpShape* leafShape, uint32_t shapeKey, void* unused, ShapeTagContext* context);
};

// src: PC_PDB_2019 (class name)
class hknpSimulationThreadContext {
public:
    uint64_t m_world_m_storage;
    uint64_t m_qualities_m_storage;
    uint64_t unk10;
    const hknpMaterial* m_materials;  // src: reasoned name
    uint64_t unk20;
    uint64_t m_motionProperties_m_storage;
    uint64_t m_modifierManager_m_storage;
    hknpShapeTagCodec* m_shapeTagCodec;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class hknpModifierSharedData;

// src: PC_PDB_2019 (class name)
struct hknpCollisionCacheDestructReason {
    enum Enum {
        REASON_CONSUMED = 3  // src: reasoned name
    };
};

// src: PC_PDB_2019 (class name)
class hknpManifoldCollisionCache {
public:
    // src: PC_PDB_2019 0x1418eb550
    void fireManifoldDestroyed(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpCollisionCacheDestructReason::Enum reason);

    uint64_t unk00;
    uint8_t m_type_m_storage;
    uint8_t m_sizeInQuads;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class hknpCachedVertexReader {
public:
    void consumeRemaining(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, hknpCdBody* __restrict cdBodyA, hknpCdBody* __restrict cdBodyB, uint16_t shapeTag);

    hknpManifoldCollisionCache* m_cache;  // src: reasoned name
    hkBool m_consumed;                   // src: reasoned name
    hkBlockStreamBase::Consumer* m_consumer;  // src: reasoned name
};

// src: PC_PDB_2019 0x141788830
void hknpCachedVertexReader::consumeRemaining(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, hknpCdBody* __restrict cdBodyA, hknpCdBody* __restrict cdBodyB, uint16_t shapeTagB)
{
    while (m_cache) {
        if (!m_consumed) {
            const hknpBody* body = cdBodyB->m_body;
            const hknpShape* leafShape = cdBodyB->m_leafShape;
            ShapeTagContext decodedShapeTagDataB;
            decodedShapeTagDataB.materialId = body->m_materialId;
            decodedShapeTagDataB.collisionFilterInfo = body->m_collisionFilterInfo;
            decodedShapeTagDataB.userData = body->m_userData;
            tl.m_shapeTagCodec->overrideInitialFilterData(5, body, leafShape, &decodedShapeTagDataB);
            tl.m_shapeTagCodec->decode(shapeTagB, 5, cdBodyB->m_body, cdBodyB->m_leafShape, leafShape, cdBodyB->m_shapeKey, 0, &decodedShapeTagDataB);
            cdBodyB->m_material = &tl.m_materials[decodedShapeTagDataB.materialId];
            m_cache->fireManifoldDestroyed(tl, sharedData, *cdBodyA, *cdBodyB, hknpCollisionCacheDestructReason::REASON_CONSUMED);
        }
        m_consumed = false;
        m_cache = static_cast<hknpManifoldCollisionCache*>(const_cast<void*>(m_consumer->consume(m_cache->m_sizeInQuads << 4)));
    }
}
}   // namespace ns_hknpCachedVertexReader_consumeRemaining

// @f4 0x141788aa0  Havok/physics/physics/collide/narrowphase/detector/signeddistancefield/hknpSignedDistanceFieldCollisionDetector.cpp:47
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCachedVertexReader_readContactPointCache {
// src: PC_PDB_2019 0x141788aa0 hknpCachedVertexReader::readContactPointCache
//      (Havok/Physics/Physics/Collide/NarrowPhase/Detector/SignedDistanceField/hknpSignedDistanceFieldCollisionDetector.cpp:47-105)
// body: rebuilt from the retail listing and the PDB line map of this function; layouts from PC_PDB_2019;
//       hkBlockStream consumer inlines from Havok 2013.2 hkBlockStream.inl; the collision-cache accessors are the
//       inline members named in PC_PDB_2019 (hknpConvexConvexCollisionCache.inl, hknpCollisionQuery.inl), each of which
//       also compiles to the bytes of its own out-of-line copy in the game (addresses at each body).
// target: ?readContactPointCache@hknpCachedVertexReader@@QEAAXAEBVhknpSimulationThreadContext@@AEBVhknpModifierSharedData@@PEIAUhknpCdBody@@2GGAEAVhkSimdFloat32@@33@Z
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

namespace hkBlockStreamBase
{
	struct Block;
	class Stream;
	struct Range;
}
namespace hkcdGsk
{
	struct Cache;
}
struct hknpCollisionCache;
struct hknpCollisionCacheType;
struct hknpCollisionCacheDestructReason;
struct hknpCollisionFlags;
struct hknpCollisionQueryType;
struct hknpGskCollisionCache;
struct hknpManifoldCollisionCache;
struct hknpManifoldSolverInfo;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpSignedDistanceFieldChildCollisionCache;
class hknpCollisionCacheConsumer;
class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpCdBody;
struct hknpCdBodyBase;
class hknpBody;
class hknpMotion;
class hknpMotionProperties;
class hknpModifierManager;
class hknpWorld;
class hknpShape;
class hknpShapeTagCodec;
class hknpMaterial;
struct hknpQueryFilterData;
class hknpCachedVertexReader;

struct hknpCollisionFlags : public hkFlags<void, int>
{
};


namespace hkcdGsk
{
	struct Cache
	{
		unsigned char m_vertexIds[4];
		unsigned char m_dimAb;
	};
}


struct hknpMaterialIdBaseDiscriminant
{
};


struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>& handle)
		: hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(handle) {}
};


struct hknpCollisionCacheType
{
	enum Enum {};
};

struct hknpCollisionCacheDestructReason
{
	enum Enum {};
};

struct hknpCollisionQueryType
{
	enum Enum
	{
		COLLISION_DETECTION = 5
	};
};

struct hknpCollisionCache
{
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	hkEnum<hknpCollisionCacheType::Enum, unsigned char> m_type;
	unsigned char m_sizeDiv16;
	__declspec(align(2)) unsigned char m_scratch[0x2];
	unsigned short m_linearTim;
	hkFlags<hknpBodyQuality::FlagsEnum, unsigned short> m_qualityFlagsOrTriggerFlags;

	// src: PC_PDB_2019 hknpCollisionCache::getSizeInBytes (hknpCollisionCache.h:56); out-of-line copy 0x14175a690
	__forceinline int getSizeInBytes() const
	{
		return m_sizeDiv16 << 4;
	}
};

struct hknpGskCollisionCache : public hknpCollisionCache
{
	hkcdGsk::Cache m_gskCache;
	unsigned char m_propertyKeysUsed;
	hknpMaterialId m_shapeBmaterialId;
	unsigned int m_propertyOffsets;
	hkPackedUnitVector8 m_separatingNormal;
};

struct hknpManifoldSolverInfo
{
	enum FlagsEnum {};
	hkHalf m_frictionRhsMultiplier;
	unsigned char m_manifoldIndex;
	hkFlags<hknpManifoldSolverInfo::FlagsEnum, unsigned char> m_flags;
};

// src: PC_PDB_2019 hknpContactPointSolverProperties (hknpConvexConvexCollisionCache.inl:363-389);
//      out-of-line copies 0x1416d4f00, 0x1416d4e10, 0x1416d51c0, 0x1416d52e0
struct hknpContactPointSolverProperties
{
	__forceinline float* getImpulsesApplied()
	{
		return (float*)this;
	}

	__forceinline float* getDistanceOffsets(int numContactPoints)
	{
		return hkAddByteOffset((float*)this, getSizeOfBuffer(numContactPoints));
	}

	__forceinline float* getPrevFrameRhs(int numContactPoints)
	{
		return hkAddByteOffset((float*)this, 2 * getSizeOfBuffer(numContactPoints));
	}

	static __forceinline int getSizeOfBuffer(int numContactPoints)
	{
		return int(HK_NEXT_MULTIPLE_OF(4, numContactPoints) * sizeof(float));
	}
};

struct hknpManifoldCollisionCache : public hknpGskCollisionCache
{
	hknpManifoldSolverInfo m_manifoldSolverInfo;
	hknpCollisionFlags m_collisionFlags;
	hkBlockStreamBase::Block* m_contactJacobianBlock;
	unsigned short m_contactJacobianOffset;
	hkHalf m_friction;
	hkHalf m_staticFrictionExtra;
	hkHalf m_restitution;
	hkHalf m_maxImpulse;
	unsigned char m_fractionOfClippedImpulseToApply;
	unsigned char m_numContactPoints;
	__declspec(align(4)) unsigned char m_scratch2[0x4];
	hkVector4f m_integratedFrictionRhs;

	// src: PC_PDB_2019 hknpManifoldCollisionCache inline accessors (hknpConvexConvexCollisionCache.inl:119-131, 189-191,
	//      253-261, 286-288, 295-300); out-of-line copies 0x14177f450, 0x1416d5230, 0x1416d5220, 0x1416d50e0,
	//      0x1417889b0, 0x1416d52f0, 0x1416d4f10, 0x1416d4e20, 0x1416d51d0
	__forceinline int getNumContactPoints() const
	{
		return m_numContactPoints;
	}

	__forceinline int getPropertyOffset(hkUint8 key) const
	{
		int index = (m_propertyOffsets >> (key * 4)) & 0xf;
		return index * 4;
	}

	__forceinline int getPropertiesBufferOffset() const
	{
		return m_scratch[1] << 4;
	}

	__forceinline int getModifierPropertiesSize() const
	{
		int isFull = m_propertyKeysUsed & 1;

		int sizeIfNotFull = HK_NEXT_MULTIPLE_OF(16, getPropertyOffset(0));
		return isFull * 64 + (1 - isFull) * sizeIfNotFull;
	}

	__forceinline int getSolverPropertiesBufferOffset() const
	{
		return getPropertiesBufferOffset() + getModifierPropertiesSize();
	}

	__forceinline hknpContactPointSolverProperties* getSolverProperties() const
	{
		return (hknpContactPointSolverProperties*)hkAddByteOffsetConst(this, getSolverPropertiesBufferOffset());
	}

	__forceinline float* getImpulsesApplied() const
	{
		return getSolverProperties()->getImpulsesApplied();
	}

	__forceinline float* getDistanceOffsets() const
	{
		return getSolverProperties()->getDistanceOffsets(m_numContactPoints);
	}

	__forceinline float* getPreviousFrameRhs() const
	{
		return getSolverProperties()->getPrevFrameRhs(m_numContactPoints);
	}

	void fireManifoldDestroyed(
		const hknpSimulationThreadContext& tl,
		const hknpModifierSharedData& sharedData,
		const hknpCdBodyBase& cdBodyA,
		const hknpCdBodyBase& cdBodyB,
		hknpCollisionCacheDestructReason::Enum reason);
};

class hknpSignedDistanceFieldChildCollisionCache : public hknpManifoldCollisionCache
{
public:
	unsigned short m_vertexIds[4];
	unsigned short m_shapeTag;
	unsigned char m_padding4[6];
};

namespace hkBlockStreamBase
{
	class Reader
	{
	protected:
		const Block* m_currentBlock;
		const char* m_currentByteLocation;
		int m_numElementsToReadInOtherBlocks;
		int m_numElementsToReadInThisBlock;
	};

	class Consumer : public Reader
	{
	protected:
		Stream* m_blockStream;
		int m_numElementsToFreeInThisBlock;
		hkThreadLocalBlockStreamAllocator* m_allocator;

		__forceinline const void* consumeAndAccessNext(int thisElemSize)
		{
			int numElementsToReadInThisBlock = m_numElementsToReadInThisBlock - 1;
			const char* nextLocation = hkAddByteOffsetConst(m_currentByteLocation, thisElemSize);
			m_numElementsToReadInThisBlock = numElementsToReadInThisBlock;
			if (numElementsToReadInThisBlock > 0)
			{
				m_currentByteLocation = nextLocation;
				return nextLocation;
			}
			else
			{
				const void* data = freeAndAdvanceToNewBlock();
				return data;
			}
		}

		const void* freeAndAdvanceToNewBlock();
	};
}

template <typename T>
class hkBlockStream
{
public:
	class Consumer : public hkBlockStreamBase::Consumer
	{
	public:
		__forceinline const T* consumeAndAccessNext(int thisElemSize)
		{
			return (const T*)hkBlockStreamBase::Consumer::consumeAndAccessNext(thisElemSize);
		}

		__forceinline const T* consumeAndAccessNext(const T* __restrict data)
		{
			return consumeAndAccessNext(data->getSizeInBytes());
		}
	};
};

class hknpCollisionCacheConsumer : public hkBlockStream<hknpCollisionCache>::Consumer
{
};

class hknpBody
{
public:
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	unsigned int m_motionId;
	unsigned int m_broadPhaseId;
	hknpMaterialId m_materialId;
	unsigned char m_pad_72[0x16];
	unsigned __int64 m_userData;
};

struct hknpQueryFilterData
{
	hknpMaterialId m_materialId;
	hkPadSpu<unsigned int> m_collisionFilterInfo;
	hkPadSpu<unsigned __int64> m_userData;

	// src: PC_PDB_2019 hknpQueryFilterData (hknpCollisionQuery.inl:47-49 and 52-56); out-of-line copies 0x14176dd50, 0x140644730
	__forceinline hknpQueryFilterData(const hknpBody& body)
	{
		setFromBody(body);
	}

	__forceinline void setFromBody(const hknpBody& body)
	{
		m_materialId = body.m_materialId;
		m_collisionFilterInfo = body.m_collisionFilterInfo;
		m_userData = body.m_userData;
	}
};

class hknpMaterial
{
public:
	unsigned __int64 m_data[10];
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
	enum Type {};
	hkEnum<hknpShapeTagCodec::Type, unsigned char> m_type;

	virtual void overrideInitialFilterData(
		hknpCollisionQueryType::Enum queryType,
		const hknpBody* body,
		const hknpShape* rootShape,
		hknpQueryFilterData* filterDataOut) const = 0;

	virtual void decode(
		unsigned short shapeTag,
		hknpCollisionQueryType::Enum queryType,
		const hknpBody* body,
		const hknpShape* rootShape,
		const hknpShape* parentShape,
		unsigned int shapeKeyInParent,
		const hknpShape* shape,
		hknpQueryFilterData* filterDataOut) const = 0;
};

struct hknpCdBodyBase
{
	const hknpBody* m_body;
	const hknpBodyQuality* m_quality;
	const hknpMotion* m_motion;
	const hknpShape* m_rootShape;
	const hknpMaterial* m_material;
	unsigned int m_shapeKey;
};

struct hknpCdBody : public hknpCdBodyBase
{
	const hknpShape* m_leafShape;
	const hkTransformf* m_transform;
};

class hknpSimulationThreadContext
{
public:
	hkPadSpu<hknpWorld*> m_world;
	hkPadSpu<const hknpBodyQuality*> m_qualities;
	hkPadSpu<unsigned int> m_numQualities;
	hkPadSpu<const hknpMaterial*> m_materials;
	hkPadSpu<unsigned int> m_numMaterials;
	hkPadSpu<const hknpMotionProperties*> m_motionProperties;
	hkPadSpu<hknpModifierManager*> m_modifierManager;
	hkPadSpu<const hknpShapeTagCodec*> m_shapeTagCodec;
};

class hknpCachedVertexReader
{
public:
	hknpSignedDistanceFieldChildCollisionCache* m_currentCache;
	hkBool m_cacheWasCopied;
	int m_nextVertexIndex;
	hknpCollisionCacheConsumer* m_srcChildCacheConsumer;

	void readContactPointCache(
		const hknpSimulationThreadContext& tl,
		const hknpModifierSharedData& sharedData,
		hknpCdBody* __restrict cdBodyA,
		hknpCdBody* __restrict cdBodyB,
		unsigned short vertexId,
		unsigned short shapeTagB,
		hkSimdFloat32& lastFrameImpulseOut,
		hkSimdFloat32& distanceOffsetOut,
		hkSimdFloat32& prevFrameRhsOut);
};

void hknpCachedVertexReader::readContactPointCache(
	const hknpSimulationThreadContext& tl,
	const hknpModifierSharedData& sharedData,
	hknpCdBody* __restrict cdBodyA,
	hknpCdBody* __restrict cdBodyB,
	unsigned short vertexId,
	unsigned short shapeTagB,
	hkSimdFloat32& lastFrameImpulseOut,
	hkSimdFloat32& distanceOffsetOut,
	hkSimdFloat32& prevFrameRhsOut)
{
	hknpSignedDistanceFieldChildCollisionCache* __restrict currentCache = m_currentCache;
	int nextVertexIndex = m_nextVertexIndex;

	while (currentCache)
	{
		if (nextVertexIndex >= currentCache->getNumContactPoints())
		{
			if (!m_cacheWasCopied)
			{
				const hknpShape* parentShapeB = cdBodyB->m_rootShape;

				hknpQueryFilterData decodedShapeTagDataB(*cdBodyB->m_body);
				tl.m_shapeTagCodec->overrideInitialFilterData(
					hknpCollisionQueryType::COLLISION_DETECTION,
					cdBodyB->m_body,
					cdBodyB->m_rootShape,
					&decodedShapeTagDataB);
				tl.m_shapeTagCodec->decode(
					shapeTagB,
					hknpCollisionQueryType::COLLISION_DETECTION,
					cdBodyB->m_body,
					cdBodyB->m_rootShape,
					parentShapeB,
					cdBodyB->m_shapeKey,
					0,
					&decodedShapeTagDataB);
				cdBodyB->m_material = &tl.m_materials[decodedShapeTagDataB.m_materialId.value()];
				currentCache->fireManifoldDestroyed(
					tl, sharedData, *cdBodyA, *cdBodyB, (hknpCollisionCacheDestructReason::Enum)3);
			}
			m_cacheWasCopied = false;
			currentCache = const_cast<hknpSignedDistanceFieldChildCollisionCache*>(
				static_cast<const hknpSignedDistanceFieldChildCollisionCache*>(
					m_srcChildCacheConsumer->consumeAndAccessNext(m_currentCache)));
			m_currentCache = currentCache;
			m_nextVertexIndex = nextVertexIndex = 0;
			continue;
		}

		const int cachedVertexId = m_currentCache->m_vertexIds[nextVertexIndex];
		if (vertexId < cachedVertexId)
		{
			break;
		}

		if (vertexId == cachedVertexId)
		{
			lastFrameImpulseOut.load<1>(&currentCache->getImpulsesApplied()[nextVertexIndex]);
			distanceOffsetOut.load<1>(&currentCache->getDistanceOffsets()[nextVertexIndex]);
			prevFrameRhsOut.load<1>(&currentCache->getPreviousFrameRhs()[nextVertexIndex]);
			m_nextVertexIndex = nextVertexIndex + 1;
			return;
		}

		nextVertexIndex++;
	}

	lastFrameImpulseOut.setZero();
	distanceOffsetOut.setZero();
	prevFrameRhsOut.setZero();
}
}   // namespace ns_hknpCachedVertexReader_readContactPointCache
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141788d70  Havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpConvexConvexCollisionCache.inl:201
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpManifoldCollisionCache_setNumContactPoints {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// body: rebuilt from the listing and PDB layouts (no SDK source for hknp); the quad-fill and word-fill loops follow the shape of hkString::memSet4 / memClear16 in Havok 2014 hkString.inl:141-158 (counted down, pointer walk); no HK_FORCE_INLINE function copied
// target: ?setNumContactPoints@hknpManifoldCollisionCache@@QEAAXH_N@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Collide/NarrowPhase/Detector/SignedDistanceField/hknpSignedDistanceFieldCollisionDetector.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkcdGsk {
	struct Cache;
}
struct hknpManifoldCollisionCache;
namespace hkcdGsk {
	struct Cache
	{
		unsigned char m_vertexIds[4];
		unsigned char m_dimAb;
	};
}
struct hknpManifoldCollisionCache : public hknpGskCollisionCache
{
	void setNumContactPoints(int numContacts, bool keepImpulses);
	hknpManifoldSolverInfo m_manifoldSolverInfo;
	hknpCollisionFlags m_collisionFlags;
	hkBlockStreamBase::Block* m_contactJacobianBlock;
	unsigned short m_contactJacobianOffset;
	hkHalf m_friction;
	hkHalf m_staticFrictionExtra;
	hkHalf m_restitution;
	hkHalf m_maxImpulse;
	unsigned char m_fractionOfClippedImpulseToApply;
	unsigned char m_numContactPoints;
	__declspec(align(4)) unsigned char m_scratch2[0x4];
	hkVector4f m_integratedFrictionRhs;
};
extern const hkVector4f g_vectorfConstants_2_m128_f32_0;

inline int hkl_impulseOffset(const hknpManifoldCollisionCache* c) throw()
{
    const int propertyBytes = ((c->m_propertyOffsets & 0xf) * 4 + 15) & ~15;
    const int hasKeys = c->m_propertyKeysUsed & 1;
    return (c->m_scratch[1] + hasKeys * 4) * 16 + (1 - hasKeys) * propertyBytes;
}

void hknpManifoldCollisionCache::setNumContactPoints(int numContacts, bool keepImpulses)
{
    if (keepImpulses)
    {
        const int oldNum = m_numContactPoints;
        m_numContactPoints = (hkUint8)numContacts;
        if (numContacts > oldNum)
        {
            hkString::memSet4(((float*)((hkUint8*)this + hkl_impulseOffset(this))) + oldNum, 0, numContacts - oldNum);
        }
        hkVector4f* dst = (hkVector4f*)((hkUint8*)this + hkl_impulseOffset(this) + ((m_numContactPoints + 3) & ~3) * 4);
        const hkVector4f v = g_vectorfConstants_2_m128_f32_0;
        for (int i = (((numContacts + 3) & ~3) * 8 >> 4) - 1; i >= 0; i--)
        {
            *(dst++) = v;
        }
    }
    else
    {
        m_numContactPoints = (hkUint8)numContacts;
        hkVector4f* dst = (hkVector4f*)((hkUint8*)this + hkl_impulseOffset(this));
        const hkVector4f v = g_vectorfConstants_2_m128_f32_0;
        for (int i = ((((hkUint8)numContacts + 3) & ~3) * 12 >> 4) - 1; i >= 0; i--)
        {
            *(dst++) = v;
        }
    }
    {
        const int propertyBytes = ((m_propertyOffsets & 0xf) * 4 + 15) & ~15;
        const int hasKeys = m_propertyKeysUsed & 1;
        const int n12 = ((m_numContactPoints + 3) & ~3) * 12;
        const int keyed = hasKeys << 6;
        m_sizeDiv16 = (hkUint8)((unsigned int)((1 - hasKeys) * propertyBytes + n12 + (m_scratch[1] << 4) + keyed) >> 4);
    }
}
}   // namespace ns_hknpManifoldCollisionCache_setNumContactPoints
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
