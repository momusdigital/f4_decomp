// Functions of Havok/physics/physics/collide/narrowphase/detector/trigger/hknpTriggerCollisionDetector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"
#include <type_traits>
#include <stdint.h>
#include "hknpCollisionTypes.h"

// @f4 0x141788f30  Havok/physics/physics/collide/narrowphase/detector/trigger/hknpTriggerCollisionDetector.cpp:21
namespace ns_hknpTriggerCollisionDetector_collide {
class hknpShape;
class hknpWorld;
class hknpShapeTagCodec;
class hknpTriangleShape;
class hkThreadLocalBlockStreamAllocator;
class hkBlockStreamCommandWriter;
struct hknpMotionProperties;
struct hknpDeactivationThreadData;
struct hknpSolverStepInfo;
struct hknpDeactivationStepInfo;
struct hknpIdxRange;
struct hknpSpaceSplitterData;
struct hknpCsContactJacInjector;
template <class T> class hknpGrid;

// src: PC_PDB_2019 0x141788f30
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
    int m_contactSolverType;
    __declspec(align(16)) std::aligned_storage<240, 16>::type m_triangleShapePrototype0;
    std::aligned_storage<240, 16>::type m_triangleShapePrototype1;
    hkPadSpu<hknpTriangleShape*> m_triangleShapePrototypes[2];
    hkPadSpu<hknpDeactivationThreadData*> m_deactivationData;
    hkPadSpu<hknpSolverStepInfo*> m_solverStepInfo;
    hkPadSpu<hknpDeactivationStepInfo*> m_deactivationStepInfo;
    hkPadSpu<hknpGrid<hknpIdxRange>*> m_cellIdxToGlobalSolverId;
    hkPadSpu<hknpSpaceSplitterData*> m_spaceSplitterData;
    hkPadSpu<bool> m_useHeapMemoryForJacobians;
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_tempAllocator;
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_heapAllocator;
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_jacobianAllocator;
    hknpCsContactJacInjector* m_jacInjectors[3];
    std::aligned_storage<256, 16>::type m_commandBlockStream;
    hkPadSpu<hkBlockStreamCommandWriter*> m_commandWriter;
};





// src: PC_PDB_2019 0x141788f30
struct hknpCollisionCache
{
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkUint8 m_type;
    hkUint8 m_sizeDiv16;
    union
    {
        hkUint16 m_value;
        bool m_triggerEventSent; // src: reasoned from the one-shot event condition
    } m_scratch;
    hkUint16 m_linearTim;
    hkUint16 m_qualityFlagsOrTriggerFlags;
};

// src: reasoned from the command header written for the trigger event
class __declspec(align(4)) hkCommand
{
public:
    enum PrimaryType
    {
        TYPE_PHYSICS_EVENT = 3
    };

    hkCommand(hkUint16 size, PrimaryType primaryType, hkUint8 secondaryType)
        : m_size(size), m_secondaryType(secondaryType), m_primaryType(primaryType), m_filterBits(0)
    {
    }

    hkUint16 m_size;
    hkUint8 m_secondaryType;
    hkEnum<PrimaryType, hkUint8> m_primaryType;
    hkUint16 m_filterBits;
};

// src: PC_PDB_2019 0x141769700
class hkBlockStreamCommandWriter : public hkReferencedObject
{
public:
    virtual void exec(const hkCommand& command);
};

// src: PC_PDB_2019 0x141789030
struct __declspec(align(16)) hknpTriggerEvent : hkCommand
{
    enum Source
    {
        SOURCE_COLLISION
    };

    enum Status
    {
        STATUS_ENTERED
    };

    hknpTriggerEvent(hknpBodyId bodyA, hknpBodyId bodyB, Source source, Status status)
        : hkCommand(sizeof(hknpTriggerEvent), TYPE_PHYSICS_EVENT, 0),
          m_bodyA(bodyA), m_bodyB(bodyB), m_source(source), m_status(status),
          m_shapeKeyA(UINT32_MAX), m_shapeKeyB(UINT32_MAX)
    {
    }

    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkEnum<Source, hkUint8> m_source;
    hkEnum<Status, hkUint8> m_status;
    hkUint32 m_shapeKeyA;
    hkUint32 m_shapeKeyB;
};

// src: PC_PDB_2019 0x1414d2fc0
class hknpCollisionDetector
{
public:
    virtual ~hknpCollisionDetector();
    virtual void collide(const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData, hknpCdBody* __restrict cdBodyA,
        const hknpShape* shapeA, hknpCdBody* __restrict cdBodyB, const hknpShape* shapeB,
        hknpCollisionCache* __restrict collisionCache, hknpCsContactJacInjector* __restrict jacInjector);
};

// src: PC_PDB_2019 0x141788f30
class hknpTriggerCollisionDetector : public hknpCollisionDetector
{
public:
    virtual void collide(const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData, hknpCdBody* __restrict cdBodyA,
        const hknpShape* shapeA, hknpCdBody* __restrict cdBodyB, const hknpShape* shapeB,
        hknpCollisionCache* __restrict collisionCache, hknpCsContactJacInjector* __restrict jacInjector);
};

// src: PC_PDB_2019 0x141788f30
void hknpTriggerCollisionDetector::collide(const hknpSimulationThreadContext& tl,
    const hknpModifierSharedData& sharedData, hknpCdBody* __restrict cdBodyA,
    const hknpShape* shapeA, hknpCdBody* __restrict cdBodyB, const hknpShape* shapeB,
    hknpCollisionCache* __restrict collisionCache, hknpCsContactJacInjector* __restrict jacInjector)
{
    if (!collisionCache->m_scratch.m_triggerEventSent)
    {
        collisionCache->m_scratch.m_triggerEventSent = true;
        hknpTriggerEvent event(cdBodyA->m_body->m_id, cdBodyB->m_body->m_id,
            hknpTriggerEvent::SOURCE_COLLISION, hknpTriggerEvent::STATUS_ENTERED);
        tl.m_commandWriter->exec(event);
    }

    collisionCache->m_linearTim = UINT16_MAX;
}
}   // namespace ns_hknpTriggerCollisionDetector_collide

// @f4 0x141788fb0  Havok/physics/physics/collide/narrowphase/detector/trigger/hknpTriggerCollisionDetector.cpp:54
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpTriggerCollisionDetector_destructCollisionCache {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141788fb0 (symbol map: hknpTriggerCollisionDetector::destructCollisionCache; the command writer at
//      hknpSimulationThreadContext+0x3a0 is an hkBlockStreamCommandWriter, whose exec(const hkCommand&) is vtable slot
//      0x20; the event is a 0x20-byte hkCommand of primary type 3 (physics events), sub type 0, with two invalid shape
//      keys)

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;


typedef hkUint32 hknpShapeKey;

class LocalHkCommand
{
public:
    LocalHkCommand(hkUint8 primaryType, hkUint16 secondaryType, int sizeInBytes)
    {
        m_sizePaddedTo16 = hkUint16((sizeInBytes + 15) & ~15);   // HK_NEXT_MULTIPLE_OF(16, sizeInBytes)
        m_filterBits = 0;
        m_primaryType = primaryType;
        m_secondaryType = secondaryType;
    }

    hkUint16 m_sizePaddedTo16;   // 00
    hkUint8 m_filterBits;        // 02
    hkUint8 m_primaryType;       // 03
    hkUint16 m_secondaryType;    // 04
};

struct hknpBinaryBodyEvent : public LocalHkCommand
{
    hknpBinaryBodyEvent(hkUint16 type, int sizeInBytes, hknpBodyId idA, hknpBodyId idB)
        : LocalHkCommand(3, type, sizeInBytes)
    {
        m_bodyIds[0] = idA;
        m_bodyIds[1] = idB;
    }

    hknpBodyId m_bodyIds[2];   // 08
};

struct hknpTriggerVolumeEvent : public hknpBinaryBodyEvent
{
    enum Status
    {
        STATUS_EXITED = 0,
        STATUS_ENTERED = 1
    };

    hknpTriggerVolumeEvent(hknpBodyId idA, hknpBodyId idB)
        : hknpBinaryBodyEvent(0, sizeof(hknpTriggerVolumeEvent), idA, idB)
    {
    }

    hkUint8 m_status;               // 10
    hkUint8 m_isTriggerBodyA;       // 11
    hknpShapeKey m_shapeKeys[2];    // 14
};

class hkBlockStreamCommandWriter : public hkReferencedObject
{
public:
    virtual void exec(const LocalHkCommand& command);   // 20
};

class hknpSimulationThreadContext
{
public:
    uint8_t unk000[0x3a0];
    hkBlockStreamCommandWriter* m_commandWriter;   // 3a0
};

class hknpCollisionCacheStream;



struct hknpCollisionCache
{
    uint8_t unk00[0xa];
    hkUint8 m_triggerStatus;   // 0a
};


// src: RTTI
class hknpTriggerCollisionDetector
{
public:
    virtual void destructCollisionCache(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
                                        hknpCollisionCache* cache, hknpCollisionCacheStream* childCdCacheStream,
                                        hknpCollisionCacheStream* childCdCacheStreamPpu,
                                        hknpCdBodyBase* __restrict cdBodyA, hknpCdBodyBase* __restrict cdBodyB,
                                        hknpCollisionCacheDestructReason::Enum reason);
};

void hknpTriggerCollisionDetector::destructCollisionCache(const hknpSimulationThreadContext& tl,
                                                          const hknpModifierSharedData& sharedData,
                                                          hknpCollisionCache* cacheToDestruct,
                                                          hknpCollisionCacheStream* childCdCacheStream,
                                                          hknpCollisionCacheStream* childCdCacheStreamPpu,
                                                          hknpCdBodyBase* __restrict cdBodyA,
                                                          hknpCdBodyBase* __restrict cdBodyB,
                                                          hknpCollisionCacheDestructReason::Enum reason)
{
    cacheToDestruct->m_triggerStatus = 2;

    hknpTriggerVolumeEvent event(cdBodyA->m_body->m_id, cdBodyB->m_body->m_id);
    event.m_status = hknpTriggerVolumeEvent::STATUS_EXITED;
    event.m_isTriggerBodyA = 1;
    event.m_shapeKeys[0] = hknpShapeKey(-1);
    event.m_shapeKeys[1] = hknpShapeKey(-1);
    tl.m_commandWriter->exec(event);
}
}   // namespace ns_hknpTriggerCollisionDetector_destructCollisionCache
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141789020  Havok/physics/physics/collide/narrowphase/detector/trigger/hknpTriggerCollisionDetector.cpp:74
class IForwarder
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Forward(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, int a7);
};

void hknpTriggerCollisionDetector_destructAndKillJacobian(void* pThis, void* tl, void* sharedData, void* cacheToDestruct, void* childCdCacheStream, void* childCdCacheStreamPpu, void* cdBodyA, void* cdBodyB, int reason)
{
    ((IForwarder*)pThis)->Forward(tl, sharedData, cacheToDestruct, childCdCacheStream, childCdCacheStreamPpu, cdBodyA, cdBodyB, reason);
}

// @f4 0x141789030  Havok/physics/physics/collide/event/hknpCollideEvents.h:143
namespace ns_hknpTriggerEvent_ctor {
struct hkCommand
{
    uint16_t m_sizePaddedTo16;
    uint8_t m_filterBits;
    uint8_t m_primaryType;
    uint16_t m_secondaryType;
};

struct hknpEvent : hkCommand
{
};


struct hknpBinaryBodyEvent : hknpEvent
{
    hknpBodyId m_bodyIds[2];
};

struct hknpTriggerEvent : hknpBinaryBodyEvent
{
    uint8_t m_source;
    uint8_t m_status;
    uint32_t m_shapeKeys[2];
};

hknpTriggerEvent* hknpTriggerEvent_ctor(hknpTriggerEvent* s, hknpBodyId idA, hknpBodyId idB, uint8_t source, uint8_t status)
{
    s->m_filterBits = 0;
    s->m_primaryType = 3;
    s->m_secondaryType = 0;
    (&s->m_sizePaddedTo16)[0] = 0x20;
    (&s->m_bodyIds[0])[0] = idA;
    s->m_bodyIds[1] = idB;
    s->m_source = source;
    (&s->m_status)[0] = status;
    (&s->m_shapeKeys[0])[0] = (uint32_t)-1;
    (&s->m_shapeKeys[1])[0] = (uint32_t)-1;
    return s;
}
}   // namespace ns_hknpTriggerEvent_ctor

// @f4 0x141789060  Havok/physics/physics/collide/narrowphase/detector/trigger/hknpTriggerCollisionCache.h:49
namespace ns_hknpTriggerCollisionCache_getState {
// src: PC_PDB_2019 0x141789060
class hknpTriggerCollisionCache {
public:
    unsigned char getState() const;
};

unsigned char hknpTriggerCollisionCache::getState() const
{
    return *(reinterpret_cast<const char*>(this) + 0xa);
}
}   // namespace ns_hknpTriggerCollisionCache_getState

// @f4 0x141789070  Havok/physics/physics/collide/narrowphase/detector/trigger/hknpTriggerCollisionCache.h:52
// src: PC_PDB_2019 0x141789070  hknpTriggerCollisionCache::setState
struct hknpTriggerCollisionCache
{
    uint8_t pad0[0xa];        // 0x00
    uint8_t state;            // 0x0a
    void setState(unsigned char state);
};

void hknpTriggerCollisionCache::setState(unsigned char state)
{
    this->state = state;
}
