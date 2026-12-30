// Functions of Havok/physics/physics/collide/narrowphase/detector/hknpCollisionDetector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "hknpCollisionTypes.h"
#include "types/hknpCollisionDetector.h"

// @f4 0x14176bab0  Havok/physics/physics/collide/narrowphase/detector/hknpCollisionDetector.cpp:26
extern "C" {
void hkBlockStreamBase_Consumer_setToRange(void*, void*, void*, void*, const void*);
void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(void*);
const void* hkBlockStreamBase_Consumer_freeAndAdvanceToNewBlock(void*);
void hkBlockStreamBase_Range_setEndPoint(void*, const void*);
}

struct StreamObj {
    uint64_t pad0;
    int32_t numElements;
};

struct WriterObj {
    StreamObj* stream;
    char* curBlock;
    int32_t curByteLocation;
    int32_t curElementCount;
};

struct ConsumerObj {
    void* stream;
    const char* curElem;
    uint32_t pad10;
    int32_t numRemaining;
    uint8_t pad18[0x18];
};

struct RangeObj {
    char* startBlock;
    uint16_t startByte;
    uint16_t startElem;
    int32_t numElements;
};

struct TaskObj {
    uint8_t pad0[0x15];
    uint8_t flag15;
    uint16_t val16;
    uint8_t pad18[8];
    RangeObj range;
};

struct WorldObj {
    uint8_t pad0[0x278];
    void* blockAlloc;
};

struct ElemHeader {
    uint64_t f0;
    uint8_t type8;
    uint8_t sizeIn16;
    uint8_t padA[0xe];
    uint16_t f18;
    uint8_t f1a;
    uint8_t pad1b[0xd];
    uint64_t f28;
    uint16_t f30;
};

extern "C" void hknpCompositeCollisionDetector_moveAndConsumeChildCachesZeroJacobianPointers(void* self, WorldObj* world, TaskObj* task, void* inStream, void* outStream, WriterObj* writer) {
    ConsumerObj consumer;
    hkBlockStreamBase_Consumer_setToRange(&consumer, world->blockAlloc, inStream, outStream, &task->range);

    RangeObj* r = &task->range;
    StreamObj* st = writer->stream;
    uint16_t startByte = (uint16_t)writer->curByteLocation;
    uint16_t startElem = (uint16_t)writer->curElementCount;
    int32_t negCount = -(st->numElements + writer->curElementCount);
    char* startBlock = writer->curBlock;
    r->startBlock = startBlock;
    r->startByte = startByte;
    r->startElem = startElem;
    r->numElements = negCount;

    const ElemHeader* elem = (const ElemHeader*)consumer.curElem;
    while (elem) {
        int32_t byteSize = (int32_t)elem->sizeIn16 << 4;
        ElemHeader* dst;
        if (writer->curByteLocation + byteSize <= 0xfe0) {
            dst = (ElemHeader*)(writer->curBlock + 0x20 + writer->curByteLocation);
        } else {
            dst = (ElemHeader*)hkBlockStreamBase_Writer_allocateAndAccessNewBlock(writer);
        }

        int32_t count = elem->sizeIn16;
        const __m128* src16 = (const __m128*)elem;
        __m128* dst16 = (__m128*)dst;
        do {
            *dst16++ = *src16++;
        } while (--count > 0);

        if (dst->type8 == 1 && dst->sizeIn16 > 2) {
            dst->f28 = 0;
            dst->f30 = 0;
        } else if (dst->type8 == 2) {
            dst->f1a = 0;
            dst->f18 = 0;
        }

        writer->curByteLocation += (int32_t)elem->sizeIn16 << 4;
        writer->curElementCount++;
        int32_t rem = consumer.numRemaining - 1;
        const char* nextElem = consumer.curElem + ((int32_t)elem->sizeIn16 << 4);
        consumer.numRemaining = rem;
        if (rem > 0) {
            consumer.curElem = nextElem;
            elem = (const ElemHeader*)nextElem;
        } else {
            elem = (const ElemHeader*)hkBlockStreamBase_Consumer_freeAndAdvanceToNewBlock(&consumer);
        }
    }

    hkBlockStreamBase_Range_setEndPoint(r, writer);
    task->val16 = 0;
    task->flag15 = 0;
}

// @f4 0x14176bc40  Havok/physics/physics/collide/narrowphase/detector/hknpCollisionDetector.cpp:70
namespace ns_hknpCompositeCollisionDetector_destructAndKillJacobian {
// Havok types (not in shared headers, flagged Q5)



struct hknpCollisionCacheStream {};



struct hknpSimulationThreadContext {
    char pad_0[0x30];
    hknpModifierManager *m_modifierManager;
};


struct hknpCollisionDetector {
    virtual ~hknpCollisionDetector() {}
    virtual void destructCollisionCache() {}
    virtual void collideWithChildren() = 0;
    virtual void destructAndKillJacobian(
        const hknpSimulationThreadContext *tl,
        const hknpModifierSharedData *sharedData,
        hknpCollisionCache *cacheToDestruct,
        hknpCollisionCacheStream *childCdCacheStream,
        hknpCollisionCacheStream *childCdCacheStreamPpu,
        hknpCdBodyBase *cdBodyA,
        hknpCdBodyBase *cdBodyB,
        hknpCollisionCacheDestructReason::Enum reason) = 0;
};

struct hknpCompositeCollisionDetector : hknpCollisionDetector {
    virtual void destructAndKillJacobian(
        const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData,
        hknpCollisionCache *cacheToDestruct,
        hknpCollisionCacheStream *childCdCacheStream,
        hknpCollisionCacheStream *childCdCacheStreamPpu,
        hknpCdBodyBase *cdBodyA,
        hknpCdBodyBase *cdBodyB,
        hknpCollisionCacheDestructReason::Enum reason);
};

struct hkBlockStreamBase {
    struct Range {
        const void *m_start;
        const void *m_end;
        unsigned int m_numElements;
        unsigned int m_elementSize;
    };
    struct Reader {
        void *pad_0;
        const void *m_currentByteLocation;
        char pad_10[4];
        int m_numElementsToReadInThisBlock;
    };
};

extern "C" void hkBlockStreamBase_Reader_setToRange(hkBlockStreamBase::Reader *reader, const hkBlockStreamBase::Range *range);
extern "C" const void *hkBlockStreamBase_Reader_advanceToNewBlock(hkBlockStreamBase::Reader *reader);

void hknpCompositeCollisionDetector::destructAndKillJacobian(  // src: PC_PDB_2019 0x14176bc40
    const hknpSimulationThreadContext& tl,
    const hknpModifierSharedData& sharedData,
    hknpCollisionCache *cacheToDestruct,
    hknpCollisionCacheStream *childCdCacheStream,
    hknpCollisionCacheStream *childCdCacheStreamPpu,
    hknpCdBodyBase *cdBodyA,
    hknpCdBodyBase *cdBodyB,
    hknpCollisionCacheDestructReason::Enum reason)
{
    hkBlockStreamBase::Reader childReader;
    hkBlockStreamBase_Reader_setToRange(&childReader, (const hkBlockStreamBase::Range *)&cacheToDestruct[2]);
    const void *m_currentByteLocation = childReader.m_currentByteLocation;
    while (m_currentByteLocation != nullptr) {
        unsigned char type = ((const unsigned char *)m_currentByteLocation)[8];
        if (type == 1) {
            cdBodyB->m_shapeKey = *(const unsigned int *)m_currentByteLocation;
        }
        else if (type == 2) {
            cdBodyA->m_shapeKey = *(const unsigned int *)m_currentByteLocation;
        }
        hknpCollisionDetector *detector = ((hknpCollisionDetector **)((const char *)tl.m_modifierManager + 0x5a8))[type];
        detector->destructAndKillJacobian(&tl, &sharedData, (hknpCollisionCache *)m_currentByteLocation,
            childCdCacheStream, childCdCacheStreamPpu, cdBodyA, cdBodyB, reason);
        int stride = 16 * ((const unsigned char *)m_currentByteLocation)[9];
        if (--childReader.m_numElementsToReadInThisBlock > 0) {
            m_currentByteLocation = (const char *)childReader.m_currentByteLocation + stride;
            childReader.m_currentByteLocation = m_currentByteLocation;
        }
        else {
            m_currentByteLocation = hkBlockStreamBase_Reader_advanceToNewBlock(&childReader);
        }
    }
}
}   // namespace ns_hknpCompositeCollisionDetector_destructAndKillJacobian

// @f4 0x14176bd80  Havok/physics/physics/collide/narrowphase/detector/hknpCollisionDetector.cpp:91
namespace ns_hknpCompositeCollisionDetector_moveChildCachesWithoutConsuming {

struct __declspec(align(16)) CacheLine
{
    float x, y, z, w;
};

class hkBlockStreamBase
{
public:
    class Writer;

    class Range
    {
    public:
        uint64_t m_data;
        uint16_t m_startBlock;
        uint16_t m_endBlock;
        uint32_t m_bytesInLastBlock;

    public:
        void setEndPoint(Writer const* __restrict writer);
    };

    class Reader
    {
    public:
        uint8_t pad0[0x18];
        void setToRange(const Range* range);

    protected:
        const void* advanceToNewBlock();
        friend class hknpCompositeCollisionDetector;
    };

    class Writer
    {
    public:
        uint8_t pad0[0x10];

    protected:
        void* allocateAndAccessNewBlock();
        friend class hknpCompositeCollisionDetector;
    };
};

struct hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
};

struct hknpCollisionCacheWriter
{
    void* m_curBlock;           // +0x00
    uint64_t m_startOfRange;    // +0x08
    int32_t m_blockOffset;      // +0x10
    uint32_t m_numEntries;      // +0x14
    uint8_t pad18[0x18];
};

struct hknpCompositeCollisionCache
{
    uint8_t pad0[0x20];
    hknpCollisionCacheRange m_childCacheRange;
    uint8_t pad30[0x10];
};


class hknpCompositeCollisionDetector : public hknpCollisionDetector
{
public:
    virtual void moveChildCachesWithoutConsuming(hknpSimulationThreadContext const& tl, hknpCompositeCollisionCache* compositeCdCache, hknpCollisionCacheWriter* childCdCacheWriter);
};

// src: PC_PDB_2019 0x14176bd80
void hknpCompositeCollisionDetector::moveChildCachesWithoutConsuming(hknpSimulationThreadContext const& tl, hknpCompositeCollisionCache* compositeCdCache, hknpCollisionCacheWriter* childCdCacheWriter)
{
    hkBlockStreamBase::Reader childReader;
    childReader.setToRange(&compositeCdCache->m_childCacheRange);

    hknpCollisionCacheRange* range = &compositeCdCache->m_childCacheRange;
    int32_t blockSize = *(int32_t*)((uint8_t*)childCdCacheWriter->m_curBlock + 8);
    uint16_t startBlock = *(uint16_t*)&childCdCacheWriter->m_blockOffset;
    uint16_t endBlock = *(uint16_t*)&childCdCacheWriter->m_numEntries;
    uint64_t writerData = childCdCacheWriter->m_startOfRange;
    const uint8_t* cursor = *(const uint8_t**)((uint8_t*)&childReader + 8);
    blockSize += childCdCacheWriter->m_numEntries;

    *(uint64_t*)range = writerData;
    *(uint16_t*)((uint8_t*)range + 8) = startBlock;
    *(uint16_t*)((uint8_t*)range + 0xa) = endBlock;
    *(uint32_t*)((uint8_t*)range + 0xc) = (uint32_t)-blockSize;

    if (cursor)
    {
        do
        {
            uint32_t cacheSize = (uint32_t)cursor[9] << 4;
            int64_t offset = childCdCacheWriter->m_blockOffset;
            const uint8_t* nextCache = cursor + 9;

            uint8_t* destination;
            if ((int32_t)(offset + (int64_t)cacheSize) <= 0xfe0)
            {
                uint8_t* rangeStart = (uint8_t*)childCdCacheWriter->m_startOfRange;
                destination = rangeStart + offset + 0x20;
            }
            else
            {
                destination = (uint8_t*)((hkBlockStreamBase::Writer*)childCdCacheWriter)->allocateAndAccessNewBlock();
            }

            int count = (int32_t)cacheSize >> 4;
            __m128* src = (__m128*)cursor;
            __m128* dst = (__m128*)destination;
            do
            {
                *dst++ = *src++;
            } while (--count > 0);
            cursor = (const uint8_t*)src;

            int32_t remaining = *(int32_t*)((uint8_t*)&childReader + 0x14) - 1;
            childCdCacheWriter->m_blockOffset += cacheSize;
            ++childCdCacheWriter->m_numEntries;
            uint32_t advance = nextCache[0] << 4;
            *(int32_t*)((uint8_t*)&childReader + 0x14) = remaining;

            if (remaining > 0)
            {
                const uint8_t* advanced = *(const uint8_t**)((uint8_t*)&childReader + 8) + (int64_t)(int32_t)advance;
                *(const uint8_t**)((uint8_t*)&childReader + 8) = advanced;
                cursor = advanced;
            }
            else
            {
                cursor = (const uint8_t*)childReader.advanceToNewBlock();
            }
        } while (cursor);
    }

    (range)->setEndPoint((const hkBlockStreamBase::Writer*)childCdCacheWriter);
}
}   // namespace ns_hknpCompositeCollisionDetector_moveChildCachesWithoutConsuming

// @f4 0x14176beb0  Havok/physics/physics/collide/narrowphase/detector/hknpCollisionDetector.cpp:109
namespace ns_hknpCompositeCollisionDetector_destructCollisionCache {
// src: PC_PDB_2019 0x14176beb0

class hkThreadLocalBlockStreamAllocator;

namespace hkBlockStreamBase {
class Stream;
class Range;

struct Consumer {
    uint64_t unk00;
    const uint8_t* cur;
    uint32_t unk10;
    int32_t numLeft;
    uint8_t unk18[0x18];

    void setToRange(hkThreadLocalBlockStreamAllocator* alloc, Stream* s1, Stream* s2, const Range* range);

    const uint8_t* advance(int32_t stride) {
        int32_t rem = --numLeft;
        const uint8_t* next = cur + stride;
        if (rem > 0) {
            cur = next;
            return next;
        }
        return (const uint8_t*)freeAndAdvanceToNewBlock();
    }

protected:
    const void* freeAndAdvanceToNewBlock();
};
} // namespace hkBlockStreamBase

struct Out_176b {
    uint8_t unk00[0x28];
    uint32_t f28;
};

struct hknpCollisionDetector {
    virtual void v0();
    virtual void collide();
    virtual void destructCollisionCache(void* ctx, void* arg2, const void* p, uint64_t z1, uint64_t z2, Out_176b* o1, Out_176b* o2, int arg8);
};

struct Table30_176b {
    uint8_t unk00[0x5a8];
    hknpCollisionDetector* handlers[16];
};

struct Context_176b {
    uint8_t unk00[0x30];
    Table30_176b* f30;
    uint8_t unk38[0x240];
    hkThreadLocalBlockStreamAllocator* alloc;
};

void target(void* unused, Context_176b* tl, void* sharedData, uint8_t* cacheToDestruct,
                      hkBlockStreamBase::Stream* childCdCacheStream, hkBlockStreamBase::Stream* childCdCacheStreamPpu,
                      Out_176b* cdBodyA, Out_176b* cdBodyB, int reason) {
    hkBlockStreamBase::Consumer cvxReader;
    cvxReader.setToRange(tl->alloc, childCdCacheStream, childCdCacheStreamPpu, (const hkBlockStreamBase::Range*)(cacheToDestruct + 0x20));
    const uint8_t* p = cvxReader.cur;
    while (p != 0) {
        uint8_t kind = p[8];
        if (kind == 1) {
            cdBodyB->f28 = *(const uint32_t*)p;
        } else if (kind == 2) {
            cdBodyA->f28 = *(const uint32_t*)p;
        }
        tl->f30->handlers[kind]->destructCollisionCache(tl, sharedData, p, 0, 0, cdBodyA, cdBodyB, reason);
        p = cvxReader.advance(p[9] << 4);
    }
}
}   // namespace ns_hknpCompositeCollisionDetector_destructCollisionCache

// @f4 0x14176c000  Havok/physics/physics/collide/narrowphase/detector/hknpCollisionDetector.cpp:129
// Minimal declarations needed for the target's signature. Only the target is defined.
class hknpCollisionCacheStream;

class hknpShapeKeyArrayCacheCdDetector {
public:
	virtual void destructCollisionCache(hknpSimulationThreadContext const& tl,
		hknpModifierSharedData const& sharedData,
		hknpCollisionCache* cacheToDestruct,
		hknpCollisionCacheStream* childCdCacheStream,
		hknpCollisionCacheStream* childCdCacheStreamPpu,
		hknpCdBodyBase* __restrict cdBodyA,
		hknpCdBodyBase* __restrict cdBodyB,
		hknpCollisionCacheDestructReason::Enum reason);
};

// src: PC_PDB_2019 0x14176c000
void hknpShapeKeyArrayCacheCdDetector::destructCollisionCache(
	hknpSimulationThreadContext const& tl,
	hknpModifierSharedData const& sharedData,
	hknpCollisionCache* cacheToDestruct,
	hknpCollisionCacheStream* childCdCacheStream,
	hknpCollisionCacheStream* childCdCacheStreamPpu,
	hknpCdBodyBase* __restrict cdBodyA,
	hknpCdBodyBase* __restrict cdBodyB,
	hknpCollisionCacheDestructReason::Enum reason)
{
}

// @f4 0x14176c010  Havok/physics/physics/collide/narrowphase/detector/hknpcollisioncacheutils.h:48
void hknpCollisionCacheUtils_getLeafShapeKeys(uint32_t *cache,uint32_t *shapeKeyA,uint32_t *shapeKeyB)
{
  if (*(char *)(cache + 2) == '\x01') {
    *shapeKeyB = *cache;
    return;
  }
  if (*(char *)(cache + 2) == '\x02') {
    *shapeKeyA = *cache;
  }
  return;
}

// @f4 0x14176c030
// src: PC_PDB_2019 0x14176c030  hknpCollisionCacheConsumer::hknpCollisionCacheConsumer()
struct hkBlockStream_Consumer_ctor
{
    hkBlockStream_Consumer_ctor();
};

hkBlockStream_Consumer_ctor::hkBlockStream_Consumer_ctor()
{
}

// @f4 0x14176c040  Havok/common/base/container/blockstream/hkBlockStreamBaseIterators.h:328
// src: PC_PDB_2019 0x14176c040  hkBlockStreamBase::Consumer::Consumer()
struct hkBlockStreamBase_Consumer_ctor
{
    hkBlockStreamBase_Consumer_ctor();
};

hkBlockStreamBase_Consumer_ctor::hkBlockStreamBase_Consumer_ctor()
{
}

// @f4 0x14176c050
// src: PC_PDB_2019 0x14176c050  hknpCollisionCacheConsumer::hknpCollisionCacheConsumer()
struct hknpCollisionCacheConsumer_ctor
{
    hknpCollisionCacheConsumer_ctor();
};

hknpCollisionCacheConsumer_ctor::hknpCollisionCacheConsumer_ctor()
{
}

// @f4 0x14176c060
// src: PC_PDB_2019 0x14176c060
// Trivial destructor of the 48-byte collision cache consumer; the class name
// is bound to a different address, so this keeps the address name.
void hkBlockStream_Consumer_dtor()
{
}

// @f4 0x14176c070
namespace ns_hkBlockStreamBase_Consumer_dtor {
// src: PC_PDB_2019 (hkBlockStreamBase::Consumer), 48 bytes
class hkBlockStreamBase {
public:
    class Consumer {
    public:
        ~Consumer();
    };
};

// Nothing owned by the base consumer.
// src: PC_PDB_2019 0x14176c070
hkBlockStreamBase::Consumer::~Consumer()
{
}
}   // namespace ns_hkBlockStreamBase_Consumer_dtor

// @f4 0x14176c080
// src: PC_PDB_2019 (hknpCollisionCacheConsumer), 48 bytes
class hknpCollisionCacheConsumer {
public:
    ~hknpCollisionCacheConsumer();
};

// Nothing owned by the base consumer.
// src: PC_PDB_2019 0x14176c080
hknpCollisionCacheConsumer::~hknpCollisionCacheConsumer()
{
}

// @f4 0x14176c090  Havok/common/base/container/blockstream/hkblockstream.inl:212
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *hkBlockStream_Consumer_access();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::hkBlockStream_Consumer_access()
{
    return form;
}

// @f4 0x14176c0a0  Havok/common/base/container/blockstream/hkblockstream.inl:165
namespace ns_hkBlockStream_Reader_advanceAndAccessNext_hknpCollisionCache {
class Reader
{
public:
    uint8_t     m_pad000[0x08];  // 0x00
    const char* m_current;       // 0x08
    uint8_t     m_pad010[0x04];  // 0x10
    int         m_counter;       // 0x14
public:
    const void* advanceAndAccessNext(const unsigned char* pData);
};

const void* hkBlockStreamBase_Reader_advanceToNewBlock(void* pThis);

const void* Reader::advanceAndAccessNext(const unsigned char* data)
{
    if (--m_counter > 0)
    {
        const char* pNew = m_current + (data[9] << 4);
        m_current = pNew;
        return pNew;
    }
    return hkBlockStreamBase_Reader_advanceToNewBlock(this);
}
}   // namespace ns_hkBlockStream_Reader_advanceAndAccessNext_hknpCollisionCache

// @f4 0x14176c0c0  Havok/common/base/container/blockstream/hkblockstream.inl:218
namespace ns_hkBlockStream_Consumer_consumeAndAccessNext_int {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkBlockStreamBase { class Consumer; }

void const* hkBlockStream_Consumer_consumeAndAccessNext_int(hkBlockStreamBase::Consumer* consumer, uint32_t index);

namespace hkBlockStreamBase
{
class Consumer
{
public:
    uint8_t unknown000[8];
    void const* block;
    uint8_t unknown010[4];
    int32_t count;

protected:
    void const* freeAndAdvanceToNewBlock();
    friend void const* ns_hkBlockStream_Consumer_consumeAndAccessNext_int::hkBlockStream_Consumer_consumeAndAccessNext_int(Consumer*, uint32_t);
};
}

void const* hkBlockStream_Consumer_consumeAndAccessNext_int(hkBlockStreamBase::Consumer* consumer, uint32_t thisElemSize)
{
    int32_t remaining = consumer->count - 1;
    void const* next = (void const*)((uintptr_t)consumer->block + (uint64_t)(int64_t)(int32_t)thisElemSize);
    consumer->count = remaining;
    if (remaining > 0)
    {
        consumer->block = next;
        return next;
    }
    return consumer->freeAndAdvanceToNewBlock();
}
}   // namespace ns_hkBlockStream_Consumer_consumeAndAccessNext_int

// @f4 0x14176c0f0  Havok/common/base/container/blockstream/hkblockstream.inl:224
namespace ns_hkBlockStream_Consumer_consumeAndAccessNext_hknpCollisionDetector {

class hkBlockStreamBase
{
public:
    class Consumer
    {
    public:
        // src: PC_PDB_2019 0x14176c0f0
        hknpCollisionCache const* consumeAndAccessNext(hknpCollisionCache const* data);

    protected:
        void const* freeAndAdvanceToNewBlock();

    private:
        int unk00;                                    // 0x00
        int unk04;                                    // 0x04
        hknpCollisionCache const* m_current;          // 0x08
        int unk10;                                    // 0x10
        int m_count;                                  // 0x14
    };
};

hknpCollisionCache const* hkBlockStreamBase::Consumer::consumeAndAccessNext(hknpCollisionCache const* data)
{
    int remaining = m_count - 1;
    int size = data->m_sizeDiv16 << 4;
    hknpCollisionCache const* next = reinterpret_cast<hknpCollisionCache const*>(reinterpret_cast<char const*>(m_current) + size);
    m_count = remaining;
    if (remaining > 0)
    {
        m_current = next;
        return next;
    }
    return static_cast<hknpCollisionCache const*>(freeAndAdvanceToNewBlock());
}
}   // namespace ns_hkBlockStream_Consumer_consumeAndAccessNext_hknpCollisionDetector

// @f4 0x14176c120  Havok/common/base/container/blockstream/hkBlockStreamBaseIterators.inl:250
namespace ns_hkBlockStreamBase_Consumer_consumeAndAccessNext {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkBlockStreamBase { class Consumer; }

void const* hkBlockStreamBase_Consumer_consumeAndAccessNext(hkBlockStreamBase::Consumer* consumer, uint32_t index);

namespace hkBlockStreamBase
{
class Consumer
{
public:
    uint8_t unknown000[8];
    void const* block;
    uint8_t unknown010[4];
    int32_t count;

protected:
    void const* freeAndAdvanceToNewBlock();
    friend void const* ns_hkBlockStreamBase_Consumer_consumeAndAccessNext::hkBlockStreamBase_Consumer_consumeAndAccessNext(Consumer*, uint32_t);
};
}

void const* hkBlockStreamBase_Consumer_consumeAndAccessNext(hkBlockStreamBase::Consumer* consumer, uint32_t thisElemSize)
{
    int32_t remaining = consumer->count - 1;
    void const* next = (void const*)((uintptr_t)consumer->block + (uint64_t)(int64_t)(int32_t)thisElemSize);
    consumer->count = remaining;
    if (remaining > 0)
    {
        consumer->block = next;
        return next;
    }
    return consumer->freeAndAdvanceToNewBlock();
}
}   // namespace ns_hkBlockStreamBase_Consumer_consumeAndAccessNext

// @f4 0x14176c150  Havok/common/base/container/blockstream/hkblockstream.inl:206
void hkBlockStreamBase_Consumer_setToRange();

void hkBlockStream_Consumer_setToRange(void)
{
    hkBlockStreamBase_Consumer_setToRange();
    return;
}

// @f4 0x14176c160  Havok/common/base/container/blockstream/hkblockstream.inl:69
namespace ns_hkBlockStream_Writer_write16_hknpCollisionCache {

struct hkBlockStreamBase
{
    struct Block
    {
        char header[0x20];
        char data[1];
    };

    class Writer
    {
    protected:
        void* allocateAndAccessNewBlock();

    public:
        void* vtbl_unused;
        Block* m_currentBlock;      // 0x08
        int m_currentByteLocation;  // 0x10
        int m_numElementsWritten;   // 0x14
    };
};

template <typename T>
struct hkBlockStream
{
    class Writer : public hkBlockStreamBase::Writer
    {
    public:
        T* write16(const T* data);
    };
};

// src: PC_PDB_2019 0x14176c160
template <>
hknpCollisionCache* hkBlockStream<hknpCollisionCache>::Writer::write16(const hknpCollisionCache* data)
{
    const int numBytes = data->m_sizeDiv16 << 4;
    char* dest;
    if (m_currentByteLocation + numBytes <= 0xfe0)
        dest = m_currentBlock->data + m_currentByteLocation;
    else
        dest = (char*)allocateAndAccessNewBlock();

    {
        const __m128* s = (const __m128*)data;
        __m128* d = (__m128*)dest;
        int numQuads = numBytes >> 4;
        do
        {
            *d++ = *s++;
        } while (--numQuads > 0);
    }

    m_currentByteLocation += numBytes;
    m_numElementsWritten++;
    return (hknpCollisionCache*)dest;
}
}   // namespace ns_hkBlockStream_Writer_write16_hknpCollisionCache

// @f4 0x14176c1e0  Havok/common/base/container/blockstream/hkblockstream.inl:48
namespace ns_hkBlockStream_Writer_write16_hknpCollisionCache_int {

class Writer
{
public:
    hknpCollisionCache* write16(const hknpCollisionCache* src, int size);

    char m_pad8[8];
    char* m_buffer;
    int m_offset;
    int m_blocks;
};

extern "C" void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(Writer* writer);

// src: PC_PDB_2019 0x14176c1e0
hknpCollisionCache* Writer::write16(const hknpCollisionCache* data, int numBytes)
{
    int offset = m_offset;
    char* dest;
    if (offset + numBytes <= 0xfe0)
        dest = m_buffer + 0x20 + offset;
    else
        dest = (char*)hkBlockStreamBase_Writer_allocateAndAccessNewBlock(this);

    int count = numBytes >> 4;
    const __m128* s = (const __m128*)data;
    __m128* d = (__m128*)dest;
    int i = count;
    do
    {
        *d++ = *s++;
    } while (--i > 0);

    m_offset += numBytes;
    ++m_blocks;
    return (hknpCollisionCache*)dest;
}
}   // namespace ns_hkBlockStream_Writer_write16_hknpCollisionCache_int
