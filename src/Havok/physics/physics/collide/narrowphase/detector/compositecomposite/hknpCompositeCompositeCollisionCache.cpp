// Functions of Havok/physics/physics/collide/narrowphase/detector/compositecomposite/hknpCompositeCompositeCollisionCache in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"
#include <type_traits>
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/hknpCompositeShape.h"

// @f4 0x1418eab50  Havok/physics/physics/collide/narrowphase/detector/compositecomposite/hknpCompositeCompositeCollisionCache.cpp:79
namespace ns_hknpCompositeCompositeCollisionCache_construct {
struct hknpShapeInstance {
  hkTransformf m_transform;
  hkVector4f m_scale;
  hkRefPtr<const hknpShape> m_shape;
  unsigned short m_shapeTag, m_destructionTag;
  unsigned char m_padding[30];
  bool isEmpty() const { return m_padding[4] != 0; }
};
class hknpCompoundShape : public hknpCompositeShape {
public:
  hkArray<hknpShapeInstance> m_instances;

  struct Iterator {
    const hkArray<hknpShapeInstance> &m_freeListArray;
    int m_index;
    __forceinline Iterator(const hkArray<hknpShapeInstance> &shapes)
        : m_freeListArray(shapes), m_index(-1) {
      next();
    }
    __forceinline hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant>
    id() const {
      return hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant>(
          m_index);
    }
    __forceinline const hknpShapeInstance &element() const {
      return m_freeListArray[id().value()];
    }
    __forceinline void next() {
      while (++m_index < m_freeListArray.getSize())
        if (!element().isEmpty())
          return;
      m_index = -1;
    }
    __forceinline bool valid() const { return m_index != -1; }
  };
  __forceinline unsigned char maxKeyBits() const {
    unsigned char bits = m_numShapeKeyBits;
    for (Iterator iter(m_instances); iter.valid(); iter.next()) {
      unsigned char child = iter.element().m_shape->m_numShapeKeyBits;
      bits = bits > child ? bits : child;
    }
    return bits;
  }
};
class hknpBody {
public:
  hkTransformf m_transform;
  unsigned int m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
  char m_aabb[16];
  unsigned m_id;
  char m_motionInfo[14];
  unsigned char m_qualityId;
};
static __forceinline bool
checkForBodySwap(const hknpBody &bodyA, const hknpBody &bodyB, unsigned flags) {
  hkBool swap = false;
  if ((flags & 1) && (bodyB.m_flags & 2))
    swap = true;
  else if ((flags & 2) && (bodyB.m_flags & 2)) {
    const hknpCompoundShape *a =
        static_cast<const hknpCompoundShape *>(bodyA.m_shape);
    const hknpCompoundShape *b =
        static_cast<const hknpCompoundShape *>(bodyB.m_shape);
    int ta = a->getType(), tb = b->getType();
    bool ca = ta == 7 || ta == 8, cb = tb == 7 || tb == 8;
    if (ca && cb) {
      unsigned char na = a->maxKeyBits(), nb = b->maxKeyBits();
      swap = nb <= na;
    } else
      swap = !ca;
  }
  return swap;
}

struct hknpBodyQuality {
  int m_priority;
  unsigned m_supportedFlags, m_requestedFlags;
  float m_contactCachingRelativeMovementThreshold;
};
struct hknpBodyQualityLibrary {
  char m_header[32];
  hknpBodyQuality m_qualities[32];
};
class hknpWorld {
public:
  char m_managers[0x5d8];
  hknpBodyQualityLibrary *m_qualityLibrary;
  char m_systems[0xb0];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};
extern void *hkBlockStreamBase_Writer_allocateAndAccessNewBlock(void *);
extern void hknpQueryAabbNmpUtil_clearNmp(hkAabb *);
extern const __m128 g_vectorfConstants_2_m128_f32_0;
class hknpCollisionCacheWriter {
public:
  void *m_stream;
  char *m_currentBlock;
  int m_currentByteOffset, m_currentBlockNumElems;
  void *reserve(int size) {
    if (m_currentByteOffset + size <= 4064)
      return m_currentBlock + 32 + m_currentByteOffset;
    return hkBlockStreamBase_Writer_allocateAndAccessNewBlock(this);
  }
};
struct hknpCompositeCompositeCollisionCache {
  unsigned m_bodyA, m_bodyB;
  unsigned char m_type, m_sizeDiv16, m_scratch[2];
  unsigned short m_linearTim, m_qualityFlagsOrTriggerFlags;
  unsigned m_numHits;
  unsigned char m_nmpTimeToLive, m_contactCacheAngularTim;
  unsigned short m_contactCacheLinearTim;
  unsigned char m_levelOfDetail, m_padding6[7];
  void *m_childBlock;
  unsigned m_childStart, m_numChildren;
  hkAabb m_nmpBuffer;
  static void construct(const hknpWorld &, const hknpBody &, const hknpBody &,
                        hknpCollisionCacheWriter *);
};
// src: PC_PDB_2019 0x1418eab50
void hknpCompositeCompositeCollisionCache::construct(
    const hknpWorld &world, const hknpBody &bodyA, const hknpBody &bodyB,
    hknpCollisionCacheWriter *cacheWriterInOut) {
  hknpCompositeCompositeCollisionCache *cache =
      static_cast<hknpCompositeCompositeCollisionCache *>(
          cacheWriterInOut->reserve(sizeof(*cache)));
  hkString::memSet16(cache, &g_vectorfConstants_2_m128_f32_0, sizeof(*cache) / 16);
  cache->m_qualityFlagsOrTriggerFlags = 0;
  cache->m_linearTim = 0;
  cache->m_scratch[1] = 0;
  cache->m_scratch[0] = 0;
  cache->m_sizeDiv16 = 5;
  cache->m_type = 4;
  hknpQueryAabbNmpUtil_clearNmp(&cache->m_nmpBuffer);
  unsigned flags = bodyA.m_flags;
  cache->m_nmpTimeToLive = 0;
  cache->m_numHits = 0;
  cache->m_childBlock = 0;
  cache->m_numChildren = 0;
  cache->m_levelOfDetail = 0;
  if (checkForBodySwap(bodyA, bodyB, flags)) {
    cache->m_bodyA = bodyB.m_id;
    cache->m_bodyB = bodyA.m_id;
  } else {
    cache->m_bodyA = bodyA.m_id;
    cache->m_bodyB = bodyB.m_id;
  }
  world.m_threadSafetyCheck.acquireReadAccess();
  const hknpBodyQualityLibrary *library = world.m_qualityLibrary;
  world.m_threadSafetyCheck.releaseReadAccess();
  const hknpBodyQuality &a = library->m_qualities[bodyA.m_qualityId];
  const hknpBodyQuality &b = library->m_qualities[bodyB.m_qualityId];
  unsigned quality = a.m_priority >= b.m_priority
                         ? b.m_supportedFlags & a.m_requestedFlags
                         : b.m_requestedFlags & a.m_supportedFlags;
  cacheWriterInOut->m_currentByteOffset += sizeof(*cache);
  ++cacheWriterInOut->m_currentBlockNumElems;
  cache->m_qualityFlagsOrTriggerFlags = static_cast<unsigned short>(quality);
}
}   // namespace ns_hknpCompositeCompositeCollisionCache_construct

// @f4 0x1418eae80  Havok/physics/physics/collide/narrowphase/detector/compositecomposite/hknpCompositeCompositeCollisionCache.cpp:17
namespace ns_hknpCompositeCompositeCollisionCache_checkForBodySwap {
struct hknpShapeInstance {
  hkTransformf m_transform;
  hkVector4f m_scale;
  hkRefPtr<const hknpShape> m_shape;
  unsigned short m_shapeTag, m_destructionTag;
  unsigned char m_padding[30];
  bool isEmpty() const { return m_padding[4] != 0; }
};
class hknpCompoundShape : public hknpCompositeShape {
public:
  hkArray<hknpShapeInstance> m_instances;

  struct Iterator {
    const hkArray<hknpShapeInstance> &m_freeListArray;
    int m_index;
    __forceinline Iterator(const hkArray<hknpShapeInstance> &shapes)
        : m_freeListArray(shapes), m_index(-1) {
      next();
    }
    __forceinline hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant>
    id() const {
      return hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant>(
          m_index);
    }
    __forceinline const hknpShapeInstance &element() const {
      return m_freeListArray[id().value()];
    }
    __forceinline void next() {
      while (++m_index < m_freeListArray.getSize())
        if (!element().isEmpty())
          return;
      m_index = -1;
    }
    __forceinline bool valid() const { return m_index != -1; }
  };
  __forceinline unsigned char maxKeyBits() const {
    unsigned char bits = m_numShapeKeyBits;
    for (Iterator iter(m_instances); iter.valid(); iter.next()) {
      unsigned char child = iter.element().m_shape->m_numShapeKeyBits;
      bits = bits > child ? bits : child;
    }
    return bits;
  }
};
class hknpBody {
public:
  hkTransformf m_transform;
  unsigned int m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
};
// src: PC_PDB_2019 0x1418eae80
bool hknpCompositeCompositeCollisionCache_checkForBodySwap(
    const hknpBody &bodyA, const hknpBody &bodyB) {
  hkBool swap = false;
  if ((bodyA.m_flags & 1) && (bodyB.m_flags & 2))
    swap = true;
  else if ((bodyA.m_flags & 2) && (bodyB.m_flags & 2)) {
    const hknpCompoundShape *a =
        static_cast<const hknpCompoundShape *>(bodyA.m_shape);
    const hknpCompoundShape *b =
        static_cast<const hknpCompoundShape *>(bodyB.m_shape);
    int ta = a->getType(), tb = b->getType();
    bool ca = ta == 7 || ta == 8, cb = tb == 7 || tb == 8;
    if (ca && cb) {
      unsigned char na = a->maxKeyBits(), nb = b->maxKeyBits();
      swap = nb <= na;
    } else
      swap = !ca;
  }
  return swap;
}
}   // namespace ns_hknpCompositeCompositeCollisionCache_checkForBodySwap

// @f4 0x1418eb0a0  Havok/physics/physics/collide/narrowphase/detector/compositecomposite/hknpCompositeCompositeCollisionCache.inl:17
namespace ns_hknpCompositeCompositeCollisionCache_init {
// src: PC_PDB_2019 0x1418eb0a0


class hknpQueryAabbNmpUtil
{
protected:
    static void clearNmp(hkAabb* nmp);
    friend struct hknpCompositeCompositeCollisionCache;
};

struct hknpCompositeCollisionCache
{
    uint64_t m_vtableOrHeader;      // +0x00
    uint32_t m_typeAndSize;         // +0x08
    uint32_t m_flags;               // +0x0c
    uint32_t m_childCount;          // +0x10
    uint8_t m_isActive;             // +0x14
    uint8_t m_unused15;             // +0x15
    uint16_t m_unused16;            // +0x16
    uint8_t m_isDirty;              // +0x18
    uint8_t m_unused19;             // +0x19
    uint16_t m_unused1a;            // +0x1a
    uint32_t m_unused1c;            // +0x1c
    uint64_t m_childCaches;         // +0x20
    uint32_t m_capacity;            // +0x28
    uint32_t m_numHits;             // +0x2c
    hkAabb m_nmp;                   // +0x30
};

struct hknpCompositeCompositeCollisionCache : public hknpCompositeCollisionCache
{
    void init();
};

void hknpCompositeCompositeCollisionCache::init()
{    const uint32_t zero = 0;
    m_typeAndSize = 0x504;
    m_flags = zero;
    hknpQueryAabbNmpUtil::clearNmp(&m_nmp);
    m_isActive = zero;
    m_childCount = zero;
    m_childCaches = zero;
    m_numHits = zero;
    m_isDirty = zero;
}
}   // namespace ns_hknpCompositeCompositeCollisionCache_init

// @f4 0x1418eb0e0  Havok/physics/physics/collide/narrowphase/detector/compositecomposite/hknpCompositeCompositeCollisionCache.inl:10
struct hknpCompositeCompositeCollisionCache;

struct hknpCompositeCompositeCollisionCache
{
    uint8_t pad0[0x10];
    int m_numHits; // +0x10
    unsigned char m_nmpTimeToLive; // +0x14
    uint8_t pad15[0x3];
    unsigned char m_levelOfDetail; // +0x18
    uint8_t pad19[0x7];
    void* m_childCacheRange_m_startBlock; // +0x20
    uint8_t pad28[0x4];
    int m_childCacheRange_m_numElements; // +0x2c
    unsigned char m30; // +0x30
    int resetCollisionCacheImpl();
};

void hknpQueryAabbNmpUtil_clearNmp(void*);

int hknpCompositeCompositeCollisionCache::resetCollisionCacheImpl()
{
    hknpQueryAabbNmpUtil_clearNmp(&m30);
    m_nmpTimeToLive = 0;
    m_numHits = 0;
    m_childCacheRange_m_startBlock = 0;
    m_childCacheRange_m_numElements = 0;
    m_levelOfDetail = 0;
    return 0;
}
