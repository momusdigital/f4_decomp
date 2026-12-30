// Functions of Havok/physics/physics/collide/narrowphase/detector/hknpCollisionCache in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"

// @f4 0x1418ecda0  Havok/physics/physics/collide/narrowphase/detector/hknpCollisionCache.cpp:71
namespace ns_hknpCollisionCache_destructAndKillJacobian {
class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireReadAccess();
  void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
  ~Accessor() { m_owner.releaseReadAccess(); }
};

struct hknpMaterialId : hkHandle<unsigned short, 65535, struct hknpMaterialIdBaseDiscriminant> {};
class hknpMotion;
class hknpShape;
class hknpMaterial {
  char properties[80];
};
class hknpMaterialLibrary {
public:
  char materialSignals[40];
  hkArray<hknpMaterial> m_entries;
};
class hknpBodyQualityLibrary {
public:
  char qualitySignals[32];
  hknpBodyQuality m_qualities[32];
};
class hknpWorld;
class hknpMotionManager;
class hknpBodyManager {
public:
  hknpWorld *m_world;
  hknpMotionManager* m_motionManager;
  hkArray<hknpBody> m_bodies;
};
class hknpMotionPropertiesLibrary;
class hknpWorld {
public:
  char referencedObject[16];
  hknpBodyManager m_bodyManager;
  char motionAndSimulation[0x5c8 - 0x30];
  hknpMaterialLibrary *m_materialLibrary;
  hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;
  hknpBodyQualityLibrary *m_qualityLibrary;
  char worldSystems[0x690 - 0x5e0];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  const hknpBody &getBody(const hknpBodyId &id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    return m_bodyManager.m_bodies[static_cast<int>(id.value())];
  }
  const hknpBodyQualityLibrary &getBodyQualityLibrary() const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    return *m_qualityLibrary;
  }
  const hknpMaterialLibrary &getMaterialLibrary() const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    return *m_materialLibrary;
  }
};
struct hknpCdBodyBase {
  const hknpBody *m_body;
  const hknpBodyQuality *m_quality;
  const hknpMotion *m_motion;
  const hknpShape *m_rootShape;
  const hknpMaterial *m_material;
  unsigned m_shapeKey;
};
struct hknpCdBody : hknpCdBodyBase {
  const hknpShape *m_leafShape;
  const hkTransformf *m_transform;
};
class hknpModifierSharedData {
public:
  void initSt(hknpWorld *world);
  const void *m_lastFrameContactData, *m_spaceSplitter;
  int m_spaceSplitterSize;
  const struct hknpSolverInfo *m_solverInfo;
  hkSimdFloat32 m_collisionTolerance;
};
struct hknpCollisionCacheDestructReason {
  enum Enum {};
};
class hknpCollisionCacheStream;
class hknpSimulationThreadContext;
struct hknpCollisionCache;
class hknpCollisionDetector {
public:
  virtual ~hknpCollisionDetector();
  virtual void collide(const hknpSimulationThreadContext &, const hknpModifierSharedData &,
                       hknpCdBody *__restrict, const hknpShape *, hknpCdBody *__restrict, const hknpShape *,
                       hknpCollisionCache *__restrict, struct hknpCsContactJacInjector *__restrict);
  virtual void destructCollisionCache(const hknpSimulationThreadContext &, const hknpModifierSharedData &,
                                      hknpCollisionCache *, hknpCollisionCacheStream *,
                                      hknpCollisionCacheStream *, hknpCdBodyBase *__restrict,
                                      hknpCdBodyBase *__restrict, hknpCollisionCacheDestructReason::Enum) = 0;
  virtual void destructAndKillJacobian(const hknpSimulationThreadContext &, const hknpModifierSharedData &,
                                       hknpCollisionCache *, hknpCollisionCacheStream *,
                                       hknpCollisionCacheStream *, hknpCdBodyBase *__restrict,
                                       hknpCdBodyBase *__restrict, hknpCollisionCacheDestructReason::Enum) = 0;
};
class hknpModifierManager {
public:
  char modifiersAndSolvers[0x5a8];
  hknpCollisionDetector *m_collisionDetectors[8];
};
class hknpSimulationThreadContext {
public:
  hknpWorld *m_world;
  char qualitiesAndMaterials[40];
  hknpModifierManager *m_modifierManager;
};
struct hknpCollisionCache {
  hknpBodyId m_bodyA, m_bodyB;
  hkUint8 m_type;
  void destructAndKillJacobian(const hknpSimulationThreadContext &tl,
                               hknpCollisionCacheStream *childCacheStream,
                               hknpCollisionCacheStream *childCacheStreamPpu, hknpBodyId bodyIdA,
                               hknpBodyId bodyIdB, hknpCollisionCacheDestructReason::Enum reason);
};

// src: PC_PDB_2019 0x1418ecda0
void hknpCollisionCache::destructAndKillJacobian(const hknpSimulationThreadContext &tl,
                                                 hknpCollisionCacheStream *childCacheStream,
                                                 hknpCollisionCacheStream *childCacheStreamPpu,
                                                 hknpBodyId bodyIdA, hknpBodyId bodyIdB,
                                                 hknpCollisionCacheDestructReason::Enum reason) {
  hknpWorld *world = tl.m_world;
  const hknpBody &bodyA = world->getBody(bodyIdA);
  const hknpBody &bodyB = world->getBody(bodyIdB);
  const hknpBodyQualityLibrary &qualities = world->getBodyQualityLibrary();
  const hknpMaterialLibrary &materials = world->getMaterialLibrary();
  hknpCdBody cdBodyA;
  const hknpBodyQuality *qualityA = &qualities.m_qualities[bodyA.m_qualityId.value()];
  const hknpMaterial *materialA = &materials.m_entries[bodyA.m_materialId.value()];
  cdBodyA.m_body = &bodyA;
  cdBodyA.m_quality = qualityA;
  cdBodyA.m_rootShape = 0;
  cdBodyA.m_motion = 0;
  cdBodyA.m_material = materialA;
  cdBodyA.m_shapeKey = ~0u;
  hknpCdBody cdBodyB;
  const hknpBodyQuality *qualityB = &qualities.m_qualities[bodyB.m_qualityId.value()];
  const hknpMaterial *materialB = &materials.m_entries[bodyB.m_materialId.value()];
  cdBodyB.m_body = &bodyB;
  cdBodyB.m_quality = qualityB;
  cdBodyB.m_rootShape = 0;
  cdBodyB.m_motion = 0;
  cdBodyB.m_material = materialB;
  cdBodyB.m_shapeKey = ~0u;
  hknpModifierSharedData sharedData;
  sharedData.initSt(world);
  tl.m_modifierManager->m_collisionDetectors[m_type]->destructAndKillJacobian(
      tl, sharedData, this, childCacheStream, childCacheStreamPpu, &cdBodyA, &cdBodyB, reason);
}
}   // namespace ns_hknpCollisionCache_destructAndKillJacobian

// @f4 0x1418ecf80  Havok/physics/physics/collide/narrowphase/detector/hknpCollisionCache.cpp:27
namespace ns_hknpCollisionShapeKeyArrayCache_construct {
namespace hkBlockStreamBase
{
    struct Stream;
    class hkThreadLocalBlockStreamAllocator;

    struct Block
    {
        enum
        {
            BLOCK_TOTAL_SIZE = 4096,
            BLOCK_HEADER_SIZE = 32,
            BLOCK_DATA_SIZE = BLOCK_TOTAL_SIZE - BLOCK_HEADER_SIZE
        };

        hkUint16 m_numElements;
        hkUint16 m_bytesUsed;
        hkUint32 unk04;
        Block* m_next;
        void* m_allocator;
        hkUint32 unk18;
        hkUint32 unk1C;
        hkUint8 m_data[BLOCK_DATA_SIZE];

        hkUint8* begin() { return m_data; }
    };

    class Writer
    {
    public:
        __forceinline void* reserveBytes(int numBytes)
        {
            int nextLocation = m_currentByteLocation + numBytes;
            if (nextLocation <= Block::BLOCK_DATA_SIZE)
            {
                return hkAddByteOffset(m_currentBlock->begin(), m_currentByteLocation);
            }
            return allocateAndAccessNewBlock();
        }

        __forceinline void advance(int numBytes)
        {
            m_currentByteLocation += numBytes;
            m_currentBlockNumElems++;
        }

    protected:
        void* allocateAndAccessNewBlock();

        hkPadSpu<Stream*> m_blockStream;
        hkPadSpu<Block*> m_currentBlock;
        hkPadSpu<int> m_currentByteLocation;
        hkPadSpu<int> m_currentBlockNumElems;
        hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_tlAllocator;
        int unk20;
        int unk24;
    };
}

template <typename T>
class hkBlockStream
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    };
};

struct hknpCollisionCache
{
    hkUint32 m_bodyA;
    hkUint32 m_bodyB;
    hkUint8 m_type;
    hkUint8 m_sizeDiv16;
    hkUint16 unk0A;
    hkUint32 unk0C;
};

class hknpCollisionCacheWriter : public hkBlockStream<hknpCollisionCache>::Writer
{
};

struct hknpCollisionShapeKeyArrayCache : public hknpCollisionCache
{
    int m_capacity;
    int m_numKeys;
    unsigned int m_firstKey;

    static hknpCollisionShapeKeyArrayCache* construct(unsigned int const* keys, int numKeys, hknpCollisionCacheWriter* cacheWriterInOut);
};

// src: PC_PDB_2019 0x1418ecf80
hknpCollisionShapeKeyArrayCache* hknpCollisionShapeKeyArrayCache::construct(unsigned int const* keys, int numKeys, hknpCollisionCacheWriter* cacheWriterInOut)
{
    int extraKeys = hkMath::max2(0, hkMath::min2(numKeys - 1, 501));
    int numBytes = ((static_cast<int>(sizeof(hknpCollisionShapeKeyArrayCache)) + extraKeys * static_cast<int>(sizeof(hkUint32))) & ~15) + 16;

    hknpCollisionShapeKeyArrayCache* cache = static_cast<hknpCollisionShapeKeyArrayCache*>(cacheWriterInOut->reserveBytes(numBytes));

    int clampedNumKeys = hkMath::min2(numKeys, 502);
    cache->m_type = 6;
    cache->unk0C = 0;
    cache->unk0A = 0;
    cache->m_sizeDiv16 = static_cast<hkUint8>(static_cast<hkUint32>(numBytes) >> 4);
    cache->m_numKeys = clampedNumKeys;
    cache->m_capacity = clampedNumKeys;

    // Q14: __restrict pointers let MSVC lower the word-copy loop to memcpy with hoisted dst and count.
    unsigned int* __restrict dst = &cache->m_firstKey;
    const unsigned int* __restrict src = keys;
    for (int i = 0; i < clampedNumKeys; ++i)
    {
        dst[i] = src[i];
    }

    cacheWriterInOut->advance(numBytes);
    return cache;
}
}   // namespace ns_hknpCollisionShapeKeyArrayCache_construct
