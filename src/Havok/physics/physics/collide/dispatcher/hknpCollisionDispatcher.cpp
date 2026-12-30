// Functions of Havok/physics/physics/collide/dispatcher/hknpCollisionDispatcher in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "hknpCollisionTypes.h"
#include "havok_base.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpBodyIdPair.h"

// @f4 0x14176a090  Havok/physics/physics/collide/dispatcher/hknpCollisionDispatcher.cpp:64
namespace ns_hknpCollisionDispatcher_ctor {
struct hknpCollisionDispatcher;
struct Object2;

struct hknpCollisionDispatcher
{
    int m_keyframeCacheCreationMask; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    uint8_t pad50[0x8];
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
    uint8_t pad78[0x8];
    void* m80; // +0x80
    void* m88; // +0x88
    void* m90; // +0x90
    uint8_t pad98[0x10];
    void* ma8; // +0xa8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

void unregisteredCacheCreator();
void nullCacheCreator();
void hknpConvexCompositeCollisionCache_construct();
void hknpCompositeCompositeCollisionCache_construct();
void hknpGskCollisionCache_construct();
void hknpSignedDistanceFieldCollisionCache_construct();

hknpCollisionDispatcher* hknpCollisionDispatcher_ctor(hknpCollisionDispatcher* apArg1)
{
    apArg1->m_keyframeCacheCreationMask = 0x70;
    Object2* cur = (Object2*)&apArg1->m10;
    __int64 cur2 = 5;
    do
    {
        ((Object2*)((uint8_t*)cur - 0x8))->m0 = unregisteredCacheCreator;
        ((Object2*)((uint8_t*)cur - 0x8))->m8 = unregisteredCacheCreator;
        ((Object2*)((uint8_t*)cur - 0x8))->m10 = unregisteredCacheCreator;
        ((Object2*)((uint8_t*)cur - 0x8))->m18 = unregisteredCacheCreator;
        ((Object2*)((uint8_t*)cur - 0x8))->m20 = unregisteredCacheCreator;
        cur = (Object2*)((uint8_t*)cur + 0x28);
        cur2 = cur2 - 1;
    } while ((cur2) != 0);
    apArg1->m8 = nullCacheCreator;
    apArg1->m10 = nullCacheCreator;
    apArg1->m30 = nullCacheCreator;
    apArg1->m18 = nullCacheCreator;
    apArg1->m58 = nullCacheCreator;
    apArg1->m20 = nullCacheCreator;
    apArg1->m80 = nullCacheCreator;
    apArg1->m28 = nullCacheCreator;
    apArg1->ma8 = nullCacheCreator;
    apArg1->m38 = hknpGskCollisionCache_construct;
    apArg1->m40 = hknpConvexCompositeCollisionCache_construct;
    apArg1->m60 = hknpConvexCompositeCollisionCache_construct;
    apArg1->m68 = hknpCompositeCompositeCollisionCache_construct;
    apArg1->m48 = hknpSignedDistanceFieldCollisionCache_construct;
    apArg1->m88 = hknpSignedDistanceFieldCollisionCache_construct;
    apArg1->m70 = hknpSignedDistanceFieldCollisionCache_construct;
    apArg1->m90 = hknpSignedDistanceFieldCollisionCache_construct;
    return apArg1;
}
}   // namespace ns_hknpCollisionDispatcher_ctor

// @f4 0x14176a150  Havok/physics/physics/collide/dispatcher/hknpCollisionDispatcher.cpp:108
namespace ns_hknpCollisionDispatcher_dispatchBodyPairs {
class hknpThreadSafetyCheck {
public:
  struct Accessor {
    hknpThreadSafetyCheck &owner;
    Accessor(hknpThreadSafetyCheck &check) : owner(check) {
      owner.acquireReadAccess();
    }
    ~Accessor() { owner.releaseReadAccess(); }
  };
  void acquireReadAccess();
  void releaseReadAccess();
};


class hknpBody {
public:
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id, m_nextAttachedBodyId;
  unsigned m_motionId, m_broadPhaseId;
  unsigned short m_materialId;
  unsigned char m_qualityId, m_timAngle;
  unsigned short m_maxTimDistance, m_maxContactDistance;
  unsigned m_indexIntoActiveListOrDeactivatedIslandId;
  hkHalf m_radiusOfComCenteredBoundingSphere;
  unsigned char m_spuFlags, m_shapeSizeDiv16;
  hkPackedUnitVector<4> m_motionToBodyRotation;
  hkUlong m_userData;
};


class hknpMaterialLibrary {
public:
  char libraryState[40];
  hknpMaterial *m_entries;
};

class hknpWorld {
public:
  char worldBase[16];
  struct {
    void *m_world;
    void *m_motionManager;
    hkArray<hknpBody> m_bodies;
  } m_bodyManager;
  char managers[0x598];
  hknpMaterialLibrary *m_materialLibrary;
  char services[0xc0];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  __forceinline const hknpBody &getBody(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor read(m_threadSafetyCheck);
    const hknpBody &body = m_bodyManager.m_bodies[static_cast<int>(id.value())];
    return body;
  }
  __forceinline const hknpMaterialLibrary *getMaterialLibrary() const {
    hknpThreadSafetyCheck::Accessor read(m_threadSafetyCheck);
    const hknpMaterialLibrary *lib = m_materialLibrary;
    return lib;
  }
};

class hkBlockStreamBase {
public:
  class Block;
  struct Stream {
    char state[8];
    int m_numTotalElements;
  };
  class Writer {
  public:
    Stream *m_blockStream;
    Block *m_currentBlock;
    int m_currentByteLocation, m_currentBlockNumElems;
  };
  class Range {
  public:
    Block *m_startBlock;
    unsigned short m_startByteLocation, m_startBlockNumElements;
    int m_numElements;
    Range() : m_numElements(0) {}
    __forceinline void setStartPoint(const Writer *__restrict it) {
      Block *block = it->m_currentBlock;
      unsigned short byteOffset =
          static_cast<unsigned short>(it->m_currentByteLocation);
      unsigned short blockCount =
          static_cast<unsigned short>(it->m_currentBlockNumElems);
      int numElements =
          -(it->m_blockStream->m_numTotalElements + it->m_currentBlockNumElems);
      m_startBlock = block;
      m_startByteLocation = byteOffset;
      m_startBlockNumElements = blockCount;
      m_numElements = numElements;
    }
    void setEndPoint(const Writer *__restrict it);
  };
  class Reader {
  public:
    Block *m_currentBlock;
    const hknpBodyIdPair *m_currentByteLocation;
    int m_numElementsToReadInOtherBlocks, m_numElementsToReadInThisBlock;
    void setToRange(const Range *);

  protected:
    const void *advanceToNewBlock();

  public:
    __forceinline const hknpBodyIdPair *advance() {
      if (--m_numElementsToReadInThisBlock > 0)
        return ++m_currentByteLocation;
      return static_cast<const hknpBodyIdPair *>(advanceToNewBlock());
    }
  };
};

class hknpCollisionCacheWriter : public hkBlockStreamBase::Writer {};

class hknpCollisionCacheRange : public hkBlockStreamBase::Range {};

class hknpTriggerCollisionCache {
public:
  static void construct(const hknpWorld &, const hknpBody &, const hknpBody &,
                        hknpCollisionCacheWriter *);
};

class hknpCollisionDispatcher {
  unsigned m_keyframeCacheCreationMask;
  typedef void (*CacheConstructor)(const hknpWorld &, const hknpBody &,
                                   const hknpBody &,
                                   hknpCollisionCacheWriter *);
  CacheConstructor m_dispatchTable[5][5];

public:
  void dispatchBodyPairs(const hknpWorld *__restrict,
                         const hkBlockStreamBase::Range &,
                         hknpCollisionCacheWriter *,
                         hkArray<hknpCollisionCacheRange> *) const;
};

// src: PC_PDB_2019 0x14176a150
void hknpCollisionDispatcher::dispatchBodyPairs(
    const hknpWorld *__restrict world,
    const hkBlockStreamBase::Range &newPairsRange,
    hknpCollisionCacheWriter *cacheWriter,
    hkArray<hknpCollisionCacheRange> *cacheRangesOut) const {
  const hknpMaterial *materials = world->getMaterialLibrary()->m_entries;
  hkBlockStreamBase::Reader newPairsReader;
  newPairsReader.setToRange(&newPairsRange);
  if (cacheRangesOut)
    cacheRangesOut->reserveExactly(cacheRangesOut->getSize() +
                                   newPairsRange.m_numElements);
  for (const hknpBodyIdPair *__restrict pair =
           newPairsReader.m_currentByteLocation;
       pair; pair = newPairsReader.advance()) {
    const hknpBody *a = &world->getBody(pair->m_bodyA);
    const hknpBody *b = &world->getBody(pair->m_bodyB);
    if (materials[a->m_materialId].m_triggerType == 1 ||
        materials[b->m_materialId].m_triggerType == 1) {
      if (!((a->m_flags | b->m_flags) & 16))
        continue;
      hknpCollisionCacheRange *range = 0;
      if (cacheRangesOut) {
        range = cacheRangesOut->expandByUnchecked(1);
        range->setStartPoint(cacheWriter);
      }
      if (pair->m_bodyA < pair->m_bodyB)
        hknpTriggerCollisionCache::construct(*world, *a, *b, cacheWriter);
      else
        hknpTriggerCollisionCache::construct(*world, *b, *a, cacheWriter);
      if (range)
        range->setEndPoint(cacheWriter);
    } else {
      if ((a->m_flags & 5) && (b->m_flags & 5) &&
          !((a->m_flags | b->m_flags) & m_keyframeCacheCreationMask))
        continue;
      const int typeA = a->m_shape->m_dispatchType;
      const int typeB = b->m_shape->m_dispatchType;

      if (typeB < typeA || (typeB == typeA && pair->m_bodyB < pair->m_bodyA)) {
        const hknpBody *tmp = a;
        a = b;
        b = tmp;
      }
      hknpCollisionCacheRange *range = 0;
      if (cacheRangesOut) {
        range = cacheRangesOut->expandByUnchecked(1);
        range->setStartPoint(cacheWriter);
      }
      m_dispatchTable[typeA][typeB](*world, *a, *b, cacheWriter);
      if (range)
        range->setEndPoint(cacheWriter);
    }
  }
}
}   // namespace ns_hknpCollisionDispatcher_dispatchBodyPairs

// @f4 0x14176a480  Havok/physics/physics/collide/dispatcher/hknpCollisionDispatcher.cpp:26
void hkErrStream_ctor(void* buffer, void* message, int size);
void hkOstream_operator_shl_char_2(void* message, const char* text);
int hkError_messageError(uint32_t id, void* message, const char* file, int line);
void hkErrStream_dtor(void* message);

extern const char str_Unregistered_cache_creator_dispatch[];
extern const char str_Collide_Dispatcher_hknpCollisionDispatch[];

void unregisteredCacheCreator()
{
    uint8_t message[0x20];
    uint8_t buffer[0x200];

    hkErrStream_ctor(message, buffer, 0x200);
    hkOstream_operator_shl_char_2(message, str_Unregistered_cache_creator_dispatch);

    if (hkError_messageError(0x30ff763a, buffer, str_Collide_Dispatcher_hknpCollisionDispatch, 0x1b))
        __debugbreak();

    hkErrStream_dtor(message);
}

// @f4 0x14176a4f0  Havok/physics/physics/collide/dispatcher/hknpCollisionDispatcher.cpp:34
// Same code as 0x140043a30 (matched). Original name unknown.

void nullCacheCreator()
{
}

// @f4 0x14176a560  Havok/common/base/container/array/hkarray.inl:65
namespace ns_hkArrayBase_hknpCollisionCacheRange_reserveExactly {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hknpCollisionCacheRange_reserveExactly(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 0x10);
    else
        slot->value = 0;
    return slot;
}
}   // namespace ns_hkArrayBase_hknpCollisionCacheRange_reserveExactly

// @f4 0x14176a5c0  Havok/physics/physics/collide/dispatcher/hknpCollisionDispatcher.inl:32
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

void hknpCollisionDispatcher_createCollisionCache(int64_t self,int typeA,int typeB,uint64_t world,uint64_t bodyA, uint64_t bodyB,uint64_t cacheWriter)
{
                     ((Callback4V)(*(uint64_t *)(self + 8 + ((int64_t)typeA * 5 + (int64_t)typeB) * 8)))((uint64_t)(world), (uint64_t)(bodyA), (uint64_t)(bodyB), (uint64_t)(cacheWriter));
  return;
}

// @f4 0x14176a670  Havok/common/base/container/array/hkarray.h:347
namespace ns_hkArray_hknpCollisionCacheRange_hkContainerHeapAllocator_reserveExactly {
// src: PDB 1.10.155
struct hkResult {
    int32_t m_enum;
};

// src: PDB 1.10.155
struct hknpCollisionCacheRange;

// src: PDB 1.10.155

// src: PDB 1.10.155
template <typename T, typename Alloc> class hkArray;

template <> class hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator> {
public:
    hknpCollisionCacheRange* m_data;           // offset 0
    int32_t m_size;                            // offset 8
    int32_t m_capacityAndFlags;                // offset 0xC

    hkResult* reserveExactly(hkResult* result, int size);
};

extern "C" void hkArrayUtil_reserve(hkResult* result, void* allocator, void* array, int reqElem, int sizeElem);

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

// hkArray<hknpCollisionCacheRange,hkContainerHeapAllocator>::reserveExactly  // src: PC_PDB_2019 0x14176a670
hkResult* hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator>::reserveExactly(hkResult* result, int size)
{
    if ((this->m_capacityAndFlags & 0x3FFFFFFF) < size) {
        hkArrayUtil_reserve(result, &hkContainerHeapAllocator_s_alloc, this, size, 16);
        return result;
    }
    result->m_enum = 0;
    return result;
}
}   // namespace ns_hkArray_hknpCollisionCacheRange_hkContainerHeapAllocator_reserveExactly
