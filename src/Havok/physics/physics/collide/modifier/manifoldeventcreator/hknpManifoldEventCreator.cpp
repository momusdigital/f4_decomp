// Functions of Havok/physics/physics/collide/modifier/manifoldeventcreator/hknpManifoldEventCreator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include "hkPlanarPrelude.h"
#include <type_traits>
#include "hknpCollisionTypes.h"

// @f4 0x14177fbf0  Havok/physics/physics/collide/modifier/manifoldeventcreator/hknpManifoldEventCreator.cpp:23
namespace ns_hknpManifoldEventCreator_manifoldCreatedCallback {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;


struct hkCommand
{
    hkCommand(hkUint8 primaryType, hkUint16 secondaryType, int sizeInBytes)
        : m_sizePaddedTo16(hkUint16(sizeInBytes)), m_filterBits(1), m_primaryType(primaryType),
          m_secondaryType(secondaryType)
    {
    }
    hkUint16 m_sizePaddedTo16;
    hkUint8 m_filterBits;
    hkUint8 m_primaryType;
    hkUint16 m_secondaryType;
};

struct hkSecondaryCommandDispatcher
{
    virtual ~hkSecondaryCommandDispatcher();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void exec(const hkCommand& command);
};


struct hknpManifoldCollisionCache
{
    char pad0[0x24];
    hkUint8 m_bodyAndMaterialFlags;
};


class hknpSimulationThreadContext
{
public:
    char pad0[0x3a0];
    hkSecondaryCommandDispatcher* m_commandDispatcher;

    void execCommand(const hkCommand& command) const { m_commandDispatcher->exec(command); }
};


struct hknpEvent : public hkCommand
{
    hknpEvent(hkUint16 subType, int sizeInBytes) : hkCommand(3, subType, sizeInBytes) {}
};

struct hknpBinaryBodyEvent : public hknpEvent
{
    hknpBinaryBodyEvent(hkUint16 subType, int sizeInBytes, hknpBodyId idA, hknpBodyId idB)
        : hknpEvent(subType, sizeInBytes)
    {
        m_bodyIds[0] = idA;
        m_bodyIds[1] = idB;
    }
    hknpBodyId m_bodyIds[2];
};

struct hknpManifoldStatusEvent : public hknpBinaryBodyEvent
{
    enum Status { MANIFOLD_CREATED = 0, MANIFOLD_DESTROYED = 1 };

    hknpManifoldStatusEvent(hknpBodyId idA, hknpBodyId idB)
        : hknpBinaryBodyEvent(1, sizeof(hknpManifoldStatusEvent), idA, idB)
    {
    }

    hkUint32 m_shapeKeys[2];
    hkUint8 m_status;
    hknpManifoldCollisionCache* m_manifoldCache;
    char pad28[8];
};

class hknpModifier
{
public:
    struct ManifoldCreatedCallbackInput
    {
        hknpManifoldCollisionCache* m_collisionCache;
        hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
        void* m_manifold;
    };
    virtual ~hknpModifier() {}
};

class hknpManifoldEventCreator : public hknpModifier
{
public:
    virtual void manifoldCreatedCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
        const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB, ManifoldCreatedCallbackInput* __restrict info);
};

// src: PC_PDB_2019 0x14177fbf0
void hknpManifoldEventCreator::manifoldCreatedCallback(const hknpSimulationThreadContext& tl,
    const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB,
    ManifoldCreatedCallbackInput* __restrict info)
{
    hknpManifoldCollisionCache* cache = info->m_collisionCache;
    if (cache->m_bodyAndMaterialFlags & 0x20)
    {
        const hkUint32 shapeKeyB = cdBodyB.m_shapeKey;
        const hkUint32 shapeKeyA = cdBodyA.m_shapeKey;
        hknpManifoldStatusEvent event(cdBodyA.m_body->m_id, cdBodyB.m_body->m_id);
        event.m_status = hknpManifoldStatusEvent::MANIFOLD_CREATED;
        event.m_manifoldCache = cache;
        event.m_shapeKeys[0] = shapeKeyA;
        event.m_shapeKeys[1] = shapeKeyB;
        tl.execCommand(event);
    }
}
}   // namespace ns_hknpManifoldEventCreator_manifoldCreatedCallback

// @f4 0x14177fc70  Havok/physics/physics/collide/modifier/manifoldeventcreator/hknpManifoldEventCreator.cpp:48
namespace ns_hknpManifoldEventCreator_manifoldProcessCallback {

struct hkCommand
{
    hkCommand(hkUint8 primaryType, hkUint16 secondaryType, int sizeInBytes)
        : m_sizePaddedTo16(hkUint16(sizeInBytes)), m_filterBits(1), m_primaryType(primaryType),
          m_secondaryType(secondaryType)
    {
    }
    hkUint16 m_sizePaddedTo16;
    hkUint8 m_filterBits;
    hkUint8 m_primaryType;
    hkUint16 m_secondaryType;
};

struct hkSecondaryCommandDispatcher
{
    virtual ~hkSecondaryCommandDispatcher();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void exec(const hkCommand& command);
};


struct hknpManifoldCollisionCache
{
    char pad0[0x24];
    hkUint8 m_bodyAndMaterialFlags;
};


class hknpSimulationThreadContext
{
public:
    char pad0[0x3a0];
    hkSecondaryCommandDispatcher* m_commandDispatcher;

    void execCommand(const hkCommand& command) const { m_commandDispatcher->exec(command); }
};


struct hknpEvent : public hkCommand
{
    hknpEvent(hkUint16 subType, int sizeInBytes) : hkCommand(3, subType, sizeInBytes) {}
};

struct hknpBinaryBodyEvent : public hknpEvent
{
    hknpBinaryBodyEvent(hkUint16 subType, int sizeInBytes, hknpBodyId idA, hknpBodyId idB)
        : hknpEvent(subType, sizeInBytes)
    {
        m_bodyIds[0] = idA;
        m_bodyIds[1] = idB;
    }
    hknpBodyId m_bodyIds[2];
};


struct hknpManifold : public hknpManifoldBase
{
    hkUint8 m_pad80[0x93 - 0x80];
    hkUint8 m_manifoldType;
    hkUint8 m_pad94[0xa8 - 0x94];
    hknpManifoldCollisionCache* m_collisionCache;
};

struct hknpManifoldStatusEvent : public hknpBinaryBodyEvent
{
    enum Status { MANIFOLD_CREATED = 0, MANIFOLD_DESTROYED = 1 };

    hknpManifoldStatusEvent(hknpBodyId idA, hknpBodyId idB)
        : hknpBinaryBodyEvent(1, sizeof(hknpManifoldStatusEvent), idA, idB)
    {
    }

    hkUint32 m_shapeKeys[2];
    hkUint8 m_status;
    hknpManifoldCollisionCache* m_manifoldCache;
    char pad28[8];
};


struct hknpManifoldProcessedEvent : public hknpBinaryBodyEvent
{
    hknpManifoldProcessedEvent(hknpBodyId idA, hknpBodyId idB)
        : hknpBinaryBodyEvent(2, sizeof(hknpManifoldProcessedEvent), idA, idB)
    {
    }

    hkUint32 m_shapeKeys[2];
    hkUint8 m_manifoldType;
    hkUint8 m_isNewManifold;
    hknpManifoldCollisionCache* m_manifoldCache;
    hknpManifoldBase m_manifold;
};

class hknpManifoldEventCreator : public hknpModifier
{
public:
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
        const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB, hknpManifold* __restrict manifold);
};

// src: PC_PDB_2019 0x14177fc70
void hknpManifoldEventCreator::manifoldProcessCallback(const hknpSimulationThreadContext& tl,
    const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB,
    hknpManifold* __restrict manifold)
{
    hknpManifoldCollisionCache* cache = manifold->m_collisionCache;
    if (cache->m_bodyAndMaterialFlags & 0x40)
    {
        const hkUint32 shapeKeyB = cdBodyB.m_shapeKey;
        const hkUint32 shapeKeyA = cdBodyA.m_shapeKey;
        hknpManifoldProcessedEvent event(cdBodyA.m_body->m_id, cdBodyB.m_body->m_id);
        event.m_manifoldType = manifold->m_manifoldType;
        event.m_manifold = *manifold;
        event.m_shapeKeys[0] = shapeKeyA;
        event.m_shapeKeys[1] = shapeKeyB;
        event.m_isNewManifold = 0;
        event.m_manifoldCache = cache;
        tl.execCommand(event);
    }
}
}   // namespace ns_hknpManifoldEventCreator_manifoldProcessCallback

// @f4 0x14177fd80  Havok/physics/physics/collide/modifier/manifoldeventcreator/hknpManifoldEventCreator.cpp:96
namespace ns_hknpManifoldEventCreator_manifoldDestroyedCallback {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;


struct hkCommand
{
    hkCommand(hkUint8 primaryType, hkUint16 secondaryType, int sizeInBytes)
        : m_sizePaddedTo16(hkUint16(sizeInBytes)), m_filterBits(1), m_primaryType(primaryType),
          m_secondaryType(secondaryType)
    {
    }
    hkUint16 m_sizePaddedTo16;
    hkUint8 m_filterBits;
    hkUint8 m_primaryType;
    hkUint16 m_secondaryType;
};

struct hkSecondaryCommandDispatcher
{
    virtual ~hkSecondaryCommandDispatcher();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void exec(const hkCommand& command);
};


struct hknpManifoldCollisionCache
{
    char pad0[0x24];
    hkUint8 m_bodyAndMaterialFlags;
};


class hknpSimulationThreadContext
{
public:
    char pad0[0x3a0];
    hkSecondaryCommandDispatcher* m_commandDispatcher;

    void execCommand(const hkCommand& command) const { m_commandDispatcher->exec(command); }
};



struct hknpEvent : public hkCommand
{
    hknpEvent(hkUint16 subType, int sizeInBytes) : hkCommand(3, subType, sizeInBytes) {}
};

struct hknpBinaryBodyEvent : public hknpEvent
{
    hknpBinaryBodyEvent(hkUint16 subType, int sizeInBytes, hknpBodyId idA, hknpBodyId idB)
        : hknpEvent(subType, sizeInBytes)
    {
        m_bodyIds[0] = idA;
        m_bodyIds[1] = idB;
    }
    hknpBodyId m_bodyIds[2];
};

struct hknpManifoldStatusEvent : public hknpBinaryBodyEvent
{
    enum Status { MANIFOLD_CREATED = 0, MANIFOLD_DESTROYED = 1 };

    hknpManifoldStatusEvent(hknpBodyId idA, hknpBodyId idB)
        : hknpBinaryBodyEvent(1, sizeof(hknpManifoldStatusEvent), idA, idB)
    {
    }

    hkUint32 m_shapeKeys[2];
    hkUint8 m_status;
    hknpManifoldCollisionCache* m_manifoldCache;
    char pad28[8];
};


class hknpManifoldEventCreator : public hknpModifier
{
public:
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
        const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpManifoldCollisionCache* __restrict cache,
        hknpCollisionCacheDestructReason::Enum reason);
};

// src: PC_PDB_2019 0x14177fd80
void hknpManifoldEventCreator::manifoldDestroyedCallback(const hknpSimulationThreadContext& tl,
    const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB,
    hknpManifoldCollisionCache* __restrict cache, hknpCollisionCacheDestructReason::Enum reason)
{
    if (cache->m_bodyAndMaterialFlags & 0x20)
    {
        const hkUint32 shapeKeyB = cdBodyB.m_shapeKey;
        const hkUint32 shapeKeyA = cdBodyA.m_shapeKey;
        hknpManifoldStatusEvent event(cdBodyA.m_body->m_id, cdBodyB.m_body->m_id);
        event.m_status = hknpManifoldStatusEvent::MANIFOLD_DESTROYED;
        event.m_manifoldCache = 0;
        event.m_shapeKeys[0] = shapeKeyA;
        event.m_shapeKeys[1] = shapeKeyB;
        tl.execCommand(event);
    }
}
}   // namespace ns_hknpManifoldEventCreator_manifoldDestroyedCallback

// @f4 0x14177fe00  Havok/physics/physics/collide/modifier/manifoldeventcreator/hknpManifoldEventCreator.cpp:75
namespace ns_hknpManifoldEventCreator_postContactJacobianReused {
class hknpWorld;
class hknpShapeTagCodec;
class hknpDeactivationThreadData;
class hknpSolverStepInfo;
class hknpDeactivationStepInfo;
class hknpSpaceSplitterData;
class hkThreadLocalBlockStreamAllocator;
class hknpCsContactJacInjector;
struct hknpIdxRange;
struct hknpStreamContactJacobian;
template <class T> class hknpGrid;

// src: Reasoned from command header size and the event dispatch fields.
class hkCommand {
public:
    enum PrimaryType : uint8_t { TYPE_PHYSICS_EVENT = 1 };
    enum DispatchType : uint16_t { DISPATCH_END_OF_STEP = 2 };

    inline hkCommand(int size, PrimaryType primaryType, uint8_t secondaryType, DispatchType dispatchType)
        : m_size(static_cast<uint16_t>(size)), m_primaryType(primaryType), m_secondaryType(secondaryType),
          m_dispatchType(dispatchType)
    {}

    uint16_t m_size;
    PrimaryType m_primaryType;
    uint8_t m_secondaryType;
    DispatchType m_dispatchType;
};

// src: PC_PDB_2019 0x141769700
class hkBlockStreamCommandWriter : public hkReferencedObject {
public:
    virtual void exec(const hkCommand& command);
};

// src: PC_PDB_2019 0x14177fe00
class hknpSimulationThreadContext {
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
    __declspec(align(16)) std::aligned_storage<240, 16>::type m_triangleShapePrototype1;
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
    __declspec(align(16)) std::aligned_storage<256, 16>::type m_commandBlockStream;
    hkPadSpu<hkBlockStreamCommandWriter*> m_commandWriter;
};

// src: Reasoned body prefix and body ID from the manifold event payload.
struct hknpBodyIdBaseDiscriminant;




struct hknpManifoldCollisionCache : hknpGskCollisionCache {
    enum CollisionFlag { ENABLE_MANIFOLD_PROCESSED_EVENTS = 0x40 };

    uint32_t m_manifoldSolverInfo;
    hkFlags<CollisionFlag, uint32_t> m_collisionFlags;
};

// src: PC_PDB_2019 type names. Command construction is inferred from the event fields.
class hknpEvent : public hkCommand {
public:
    inline hknpEvent(int size, uint8_t type)
        : hkCommand(size, TYPE_PHYSICS_EVENT, type, DISPATCH_END_OF_STEP)
    {}
};

class hknpBinaryBodyEvent : public hknpEvent {
public:
    inline hknpBinaryBodyEvent(int size, uint8_t type, hknpBodyId bodyIdA, hknpBodyId bodyIdB)
        : hknpEvent(size, type)
    {
        // Q14: Store the second body ID before the first.
        m_bodyIds[1] = bodyIdB;
        m_bodyIds[0] = bodyIdA;
    }

    hknpBodyId m_bodyIds[2];
};

// src: PC_PDB_2019 0x141739b30 for the event name. Payload names are reasoned.
class hknpManifoldProcessedEvent : public hknpBinaryBodyEvent {
public:
    enum { MANIFOLD_PROCESSED = 3 };
    enum { INVALID_JACOBIAN_INDEX = -1 };

    inline hknpManifoldProcessedEvent(hknpBodyId bodyIdA, hknpBodyId bodyIdB,
                                      uint32_t shapeKeyA, uint32_t shapeKeyB)
        : hknpBinaryBodyEvent(sizeof(*this), MANIFOLD_PROCESSED, bodyIdA, bodyIdB)
    {
        m_shapeKeys[0] = shapeKeyA;
        m_shapeKeys[1] = shapeKeyB;
        m_numContactPoints = 0;
        m_manifoldType = 0;
    }

    uint32_t m_shapeKeys[2];
    uint8_t m_numContactPoints;
    uint8_t m_manifoldType;
    const hknpManifoldCollisionCache* m_collisionCache;
    const hknpStreamContactJacobian* m_contactJacobian;
    int m_contactJacobianIndex;
    __declspec(align(16)) std::aligned_storage<112, 16>::type m_contactPoints;
};

class hknpManifoldEventCreator {
public:
    virtual void postContactJacobianReused(const hknpSimulationThreadContext& tl,
                                           const hknpSolverInfo& solverInfo,
                                           const hknpCdBodyBase& cdBodyA,
                                           const hknpCdBodyBase& cdBodyB,
                                           hknpManifoldCollisionCache* cache,
                                           hknpStreamContactJacobian* jac);
};

static_assert(sizeof(hknpManifoldProcessedEvent) == 176, "Manifold processed command size");
static_assert(offsetof(hknpSimulationThreadContext, m_commandWriter) == 928, "Command writer offset");
static_assert(offsetof(hknpBody, m_id) == 96, "Body ID offset");

// src: PC_PDB_2019 0x14177fe00
void hknpManifoldEventCreator::postContactJacobianReused(const hknpSimulationThreadContext& tl,
                                                        const hknpSolverInfo&,
                                                        const hknpCdBodyBase& cdBodyA,
                                                        const hknpCdBodyBase& cdBodyB,
                                                        hknpManifoldCollisionCache* cache,
                                                        hknpStreamContactJacobian*)
{
    if (cache->m_collisionFlags.anyIsSet(hknpManifoldCollisionCache::ENABLE_MANIFOLD_PROCESSED_EVENTS)) {
        hknpManifoldProcessedEvent event(cdBodyA.m_body->m_id, cdBodyB.m_body->m_id,
                                         cdBodyA.m_shapeKey, cdBodyB.m_shapeKey);
        event.m_collisionCache = cache;
        event.m_contactJacobianIndex = hknpManifoldProcessedEvent::INVALID_JACOBIAN_INDEX;
        tl.m_commandWriter->exec(event);
    }
}
}   // namespace ns_hknpManifoldEventCreator_postContactJacobianReused
