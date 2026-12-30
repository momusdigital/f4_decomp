// Functions of Havok/physics/physics/dynamics/modifier/trigger/hknpTriggerModifier in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstddef>
#include <atomic>
#include "hknpSolverInfo.h"
#include "hknpCollisionTypes.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"

// @f4 0x14177e8e0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:691
namespace ns_hkMath_quadFabs_hknpTriggerModifier {
// Quad of four floats the engine's math helpers work on.
typedef __m128 hkQuad;

namespace hkMath
{
hkQuad quadFabs(const hkQuad& q);
}

// src: PC_PDB_2019 0x14177e8e0
hkQuad hkMath::quadFabs(const hkQuad& v)
{
    __m128i i = _mm_castps_si128(v);
    i = _mm_slli_epi32(i, 1);
    i = _mm_srli_epi32(i, 1);
    return _mm_castsi128_ps(i);
}
}   // namespace ns_hkMath_quadFabs_hknpTriggerModifier

// @f4 0x14177e900  Havok/physics/physics/dynamics/modifier/trigger/hknpTriggerModifier.cpp:24
namespace ns_hknpTriggerModifier_manifoldCreatedCallback {
struct hknpWorld;
struct hknpMotionProperties;
struct hknpModifierManager;
struct hknpShapeTagCodec;
struct hknpTriangleShape;
struct hknpDeactivationThreadData;
struct hknpSolverStepInfo;
struct hknpDeactivationStepInfo;
struct hknpIdxRange;
template <class T> struct hknpGrid;
struct hknpSpaceSplitterData;
struct hkThreadLocalBlockStreamAllocator;
struct hknpCsContactJacInjector;
struct hknpCommandGrid;
struct hknpMaterial;
class hkCommand;
class hkBlockStreamCommandWriter;
struct hknpShape;
struct hknpManifold;

enum hknpContactSolverType {
    HKNP_CONTACT_SOLVER_TYPE_INVALID = 0
};


struct __declspec(align(16)) hknpInplaceTriangleShape {
    uint64_t unk00, unk08, m_motion, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70,
        unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
};

template <class T>
struct __declspec(align(16)) hkBlockStream {
    uint64_t unk00, unk08, m_motion, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70,
        unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8,
        unkF0, unkF8;
};

struct __declspec(align(16)) LinkedRange {
    uint64_t unk00, unk08, m_motion, unk18;
};

class hknpSimulationThreadContext {
public:
    hknpWorld* m_world;
    const hknpBodyQuality* m_qualities;
    unsigned int m_numQualities;
    uint32_t unk14;
    const hknpMaterial* m_materials;
    unsigned int m_numMaterials;
    uint32_t unk24;
    const hknpMotionProperties* m_motionProperties;
    hknpModifierManager* m_modifierManager;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpContactSolverType m_contactSolverType;
    uint32_t unk44;
    uint64_t unk48;
    hknpInplaceTriangleShape m_triangleShapePrototype0;
    hknpInplaceTriangleShape m_triangleShapePrototype1;
    hknpTriangleShape* m_triangleShapePrototypes[2];
    hknpDeactivationThreadData* m_deactivationData;
    hknpSolverStepInfo* m_solverStepInfo;
    hknpDeactivationStepInfo* m_deactivationStepInfo;
    hknpGrid<hknpIdxRange>* m_cellIdxToGlobalSolverId;
    hknpSpaceSplitterData* m_spaceSplitterData;
    bool m_useHeapMemoryForJacobians;
    uint8_t unk269, unk26A, unk26B, unk26C, unk26D, unk26E, unk26F;
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;
    hkThreadLocalBlockStreamAllocator* m_jacobianAllocator;
    hknpCsContactJacInjector* m_jacInjectors[3];
    hkBlockStream<hkCommand> m_commandBlockStream;
    hkBlockStreamCommandWriter* m_commandWriter;
    hknpCommandGrid* m_commandGrid;
    LinkedRange m_currentGridEntryRange;
    int m_currentGridEntryDebug;
};

static_assert(offsetof(hknpSimulationThreadContext, m_commandWriter) == 0x3a0, "layout");
static_assert(sizeof(hknpSimulationThreadContext) == 0x3e0, "layout");

class hkCommand {
public:
    hkCommand(unsigned char primaryType, unsigned short secondaryType, int sizeInBytes) {
        m_sizePaddedTo16 = static_cast<unsigned short>((sizeInBytes + 15) & ~15);
        m_filterBits = 0;
        m_primaryType = primaryType;
        m_secondaryType = secondaryType;
    }

    unsigned short m_sizePaddedTo16;
    unsigned char m_filterBits;
    unsigned char m_primaryType;
    unsigned short m_secondaryType;
};

class hkBlockStreamCommandWriter {
public:
    virtual ~hkBlockStreamCommandWriter();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void exec(const hkCommand& command);
};

struct hknpBody {
    uint64_t unk00, unk08, m_motion, unk18, unk20, unk28, unk30, unk38;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    uint64_t unk48, unk50, unk58;
    hknpBodyId m_id;
};

struct hknpMaterial {
    uint64_t unk00, unk08;
    uint8_t m_triggerType;
};

class hknpBodyQuality;
class hknpMotion;
struct hknpCdBodyBase {
    const hknpBody* m_body;
    const hknpBodyQuality* m_quality;
    const hknpMotion* m_motion;
    const hknpShape* m_rootShape;
    const hknpMaterial* m_material;
    uint32_t m_shapeKey;
    uint32_t unk2C;
};

struct hknpCdBody : public hknpCdBodyBase {
    const hknpShape* m_leafShape;
    const hkTransformf* m_transform;
};

static_assert(offsetof(hknpCdBody, m_leafShape) == 48, "layout");
static_assert(offsetof(hknpCdBody, m_transform) == 56, "layout");
static_assert(sizeof(hknpCdBody) == 64, "layout");

struct hknpManifoldCollisionCache {
    uint64_t unk00;
    uint32_t unk08;
    uint16_t m_linearTim;
    uint16_t m_bodyAndMaterialFlags;
    uint64_t m_motion, unk18;
    uint8_t unk20, unk21, unk22;
    uint8_t m_triggerFlags;
    uint32_t m_disabledModifiers;
    uint64_t unk28, unk30;
    uint16_t m_maxNumContacts;
    uint8_t m_numContacts;
};

struct hknpTriggerEvent : public hkCommand {
    enum Source {
        SOURCE_TRIGGER_VOLUME = 1
    };

    enum Status {
        STATUS_ENTERED = 0,
        STATUS_EXITED = 1
    };

    hknpTriggerEvent(
        hknpBodyId bodyIdA,
        hknpBodyId bodyIdB,
        Source source,
        Status status,
        uint32_t shapeKeyA,
        uint32_t shapeKeyB)
        : hkCommand(3, 0, sizeof(hknpTriggerEvent))
    {
        m_bodyIds[0] = bodyIdA;
        m_bodyIds[1] = bodyIdB;
        m_source = static_cast<uint8_t>(source);
        m_status = static_cast<uint8_t>(status);
        m_shapeKeys[0] = shapeKeyA;
        m_shapeKeys[1] = shapeKeyB;
    }

    hknpBodyId m_bodyIds[2];
    uint8_t m_source;
    uint8_t m_status;
    uint32_t m_shapeKeys[2];
};

class hknpModifierSharedData;

class hknpModifier {
public:
    struct ManifoldCreatedCallbackInput {
        hknpManifoldCollisionCache* m_collisionCache;
        hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
        hknpManifold* m_manifold;
    };

    virtual ~hknpModifier();
    virtual void getEnabledFunctions();
    virtual void manifoldCreatedCallback(
        const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData,
        const hknpCdBody& cdBodyA,
        const hknpCdBody& cdBodyB,
        ManifoldCreatedCallbackInput* __restrict info) = 0;
};

class hknpTriggerModifier : public hknpModifier {
public:
    virtual void manifoldCreatedCallback(
        const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData,
        const hknpCdBody& cdBodyA,
        const hknpCdBody& cdBodyB,
        ManifoldCreatedCallbackInput* __restrict info);
};

// src: PC_PDB_2019 0x14177e900
void hknpTriggerModifier::manifoldCreatedCallback(
    const hknpSimulationThreadContext& tl,
    const hknpModifierSharedData&,
    const hknpCdBody& cdBodyA,
    const hknpCdBody& cdBodyB,
    ManifoldCreatedCallbackInput* __restrict info)
{
    hknpManifoldCollisionCache* __restrict cache = info->m_collisionCache;
    cache->m_bodyAndMaterialFlags |= 4;
    if ((cdBodyA.m_body->m_flags | cdBodyB.m_body->m_flags) & 0x10) {
        if (((cdBodyA.m_body->m_flags & 0x10) && cdBodyA.m_material->m_triggerType == 3) ||
            ((cdBodyB.m_body->m_flags & 0x10) && cdBodyB.m_material->m_triggerType == 3)) {
            cache->m_maxNumContacts = 0;
            cache->m_numContacts = 0;
            return;
        }
        cache->m_disabledModifiers |= 0x200;
        hknpTriggerEvent event(
            cdBodyA.m_body->m_id,
            cdBodyB.m_body->m_id,
            hknpTriggerEvent::SOURCE_TRIGGER_VOLUME,
            hknpTriggerEvent::STATUS_ENTERED,
            cdBodyA.m_shapeKey,
            cdBodyB.m_shapeKey);
        tl.m_commandWriter->exec(event);
        cache->m_triggerFlags |= 8;
    } else {
        cache->m_disabledModifiers |= 0x200;
    }
}
}   // namespace ns_hknpTriggerModifier_manifoldCreatedCallback

// @f4 0x14177ea10  Havok/physics/physics/dynamics/modifier/trigger/hknpTriggerModifier.cpp:80
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hknpTriggerModifier_manifoldProcessCallback {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE


class hkCommand
{
public:
    enum PrimaryType
    {
        TYPE_DEBUG_DISPLAY = 0,
        TYPE_PHYSICS_API = 1,
        TYPE_PHYSICS_INTERNAL = 2,
        TYPE_PHYSICS_EVENTS = 3
    };

    hkCommand(PrimaryType primaryType, unsigned short secondaryType, int sizeInBytes)
        : m_sizePaddedTo16(static_cast<unsigned short>((sizeInBytes + 15) & ~15)), m_filterBits(0), m_primaryType(static_cast<unsigned char>(primaryType)), m_secondaryType(secondaryType)
    {
    }

    unsigned short m_sizePaddedTo16;
    unsigned char m_filterBits;
    unsigned char m_primaryType;
    unsigned short m_secondaryType;
};

struct hknpEvent : public hkCommand
{
    enum EventType
    {
        TRIGGER = 0
    };

    hknpEvent(EventType type, int sizeInBytes) : hkCommand(TYPE_PHYSICS_EVENTS, static_cast<unsigned short>(type), sizeInBytes) {}
};

struct hknpBinaryBodyEvent : public hknpEvent
{
    hknpBinaryBodyEvent(EventType type, int sizeInBytes, hknpBodyId bodyIdA, hknpBodyId bodyIdB) : hknpEvent(type, sizeInBytes)
    {
        m_bodyIds[1] = bodyIdB;
        m_bodyIds[0] = bodyIdA;
    }

    hknpBodyId m_bodyIds[2];
};

struct hknpTriggerEvent : public hknpBinaryBodyEvent
{
    enum Source
    {
        SOURCE_BROAD_PHASE = 0,
        SOURCE_NARROW_PHASE = 1,
        SOURCE_CONTACT_SOLVER = 2
    };

    enum Status
    {
        STATUS_ENTERED = 0,
        STATUS_EXITED = 1,
        STATUS_UPDATED = 2
    };

    hknpTriggerEvent(hknpBodyId bodyIdA, unsigned int shapeKeyA, hknpBodyId bodyIdB, unsigned int shapeKeyB, Source source, Status status)
        : hknpBinaryBodyEvent(TRIGGER, sizeof(hknpTriggerEvent), bodyIdA, bodyIdB), m_source(static_cast<unsigned char>(source)), m_status(static_cast<unsigned char>(status))
    {
        m_shapeKeys[0] = shapeKeyA;
        m_shapeKeys[1] = shapeKeyB;
    }

    unsigned char m_source;
    unsigned char m_status;
    unsigned int m_shapeKeys[2];
};

class hkBlockStreamCommandWriter
{
public:
    virtual ~hkBlockStreamCommandWriter();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void exec(const hkCommand& command);
};

class hknpSimulationThreadContext
{
public:
    unsigned char unknown000[0x3a0];
    hkPadSpu<hkBlockStreamCommandWriter*> m_commandWriter;
    unsigned char unknown3a8[0x38];
};

class hknpBody;
class hknpShape;

class hknpBody
{
public:
    hkTransformf m_transform;
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    unsigned char unknown050[16];
    hknpBodyId m_id;
};

struct hknpMaterial
{
    hkStringPtr m_name;
    unsigned int m_isExclusive;
    unsigned int m_flags;
    unsigned char m_triggerType;
    hkUFloat8 m_triggerManifoldTolerance;
};

struct hknpCdBodyBase
{
    const hknpBody* m_body;
    unsigned char unknown008[0x18];
    const hknpMaterial* m_material;
    unsigned int m_shapeKey;
    unsigned char unknown02c[4];
};

struct hknpCdBody : public hknpCdBodyBase
{
    const hknpShape* m_leafShape;
    const hkTransformf* m_transform;
};

struct hknpManifoldCollisionCache
{
    enum SolverFlag
    {
        WAS_TRIGGER_ENTERED = 8,
        WAS_TRIGGER_PENETRATING = 0x10
    };

    unsigned char unknown000[0xc];
    unsigned short m_linearTim;
    unsigned short m_qualityFlagsOrTriggerFlags;
    unsigned char getClassType[0x13];
    unsigned char m_solverFlags;
    unsigned int m_enabledModifiers;
    void* m_triggerData;
    unsigned short m_triggerState;
    unsigned char unknown032[6];
    unsigned short m_maxNumContacts;
    unsigned char m_numContacts;
    unsigned char unknown03b[0x15];
};


struct hknpManifoldBase : public hkcdManifold4
{
};

struct hknpPaddedManifold : public hknpManifoldBase
{
    hkVector4f m_gskPosition;
    unsigned char m_manifoldType;
    unsigned char m_useIncreasedIterations;
    unsigned char m_isNewSurface;
    unsigned char m_isNewManifold;
    int m_numVerticesOfQuad;
    const hknpMaterial* m_materialB;
    unsigned int m_shapeKeyA;
    unsigned int m_shapeKeyB;
    hknpManifoldCollisionCache* m_collisionCache;
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
};

struct hknpManifold : public hknpPaddedManifold
{
    unsigned char unknown0b8[0x48];
};

template<class T> class hkBlockStream;
class hknpSpaceSplitter;

class hknpModifierSharedData
{
public:
    hkPadSpu<hkBlockStream<char>*> m_lastFrameContactData;
    hkPadSpu<hknpSpaceSplitter*> m_spaceSplitter;
    hkPadSpu<unsigned int> m_spaceSplitterSize;
    hkPadSpu<const hknpSolverInfo*> m_solverInfo;
    hkSimdFloat32 m_collisionTolerance;
};

class hknpModifier
{
public:
    virtual ~hknpModifier();
};

class hknpTriggerModifier : public hknpModifier
{
public:
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA,
                                         const hknpCdBody& cdBodyB, hknpManifold* __restrict manifold);
};

// src: PC_PDB_2019 0x14177ea10
void hknpTriggerModifier::manifoldProcessCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA,
                                                  const hknpCdBody& cdBodyB, hknpManifold* __restrict manifold)
{
    hkSimdFloat32 distance;
    if ((cdBodyA.m_body->m_flags | cdBodyB.m_body->m_flags) & 0x10)
    {
        hkSimdFloat32 tolerance = hkSimdFloat32::fromFloat(cdBodyA.m_material->m_triggerManifoldTolerance);
        tolerance.setMin(tolerance,
                         hkSimdFloat32::fromFloat(cdBodyB.m_material->m_triggerManifoldTolerance));
        const hkSimdFloat32 minimumDistance = hkSimdFloat32::fromFloat(manifold->m_minimumDistance);
        hknpManifoldCollisionCache* cache = manifold->m_collisionCache;
        if (minimumDistance.isLessZero())
        {
            cache->m_solverFlags |= hknpManifoldCollisionCache::WAS_TRIGGER_PENETRATING;
            if (!(cache->m_solverFlags & hknpManifoldCollisionCache::WAS_TRIGGER_ENTERED))
            {
                unsigned int shapeKeyA = cdBodyA.m_shapeKey;
                unsigned int shapeKeyB = cdBodyB.m_shapeKey;
                hknpBodyId bodyIdB = cdBodyB.m_body->m_id;
                std::atomic_signal_fence(std::memory_order_seq_cst); // Q14: ordering fence before the event is filled in
                hknpTriggerEvent event(cdBodyA.m_body->m_id, shapeKeyA, bodyIdB, shapeKeyB, hknpTriggerEvent::SOURCE_NARROW_PHASE, hknpTriggerEvent::STATUS_ENTERED);
                tl.m_commandWriter->exec(event);
                cache->m_solverFlags |= hknpManifoldCollisionCache::WAS_TRIGGER_ENTERED;
            }
        }
        else
        {
            cache->m_solverFlags &= ~static_cast<unsigned char>(hknpManifoldCollisionCache::WAS_TRIGGER_PENETRATING);
        }
        distance.setAbs(minimumDistance);
        distance.add(tolerance);
    }
    else
    {
        distance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    }
    hkSimdFloat32 scaled = sharedData.m_solverInfo->m_distanceToLinearTim * distance;
    manifold->m_manifoldType = 1;
    scaled.storeSaturateUint16(&manifold->m_collisionCache->m_linearTim);
}
}   // namespace ns_hknpTriggerModifier_manifoldProcessCallback
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x14177ec00  Havok/physics/physics/dynamics/modifier/trigger/hknpTriggerModifier.cpp:141
namespace ns_hknpTriggerModifier_manifoldDestroyedCallback {
// src: PC_PDB_2019 0x14177ec00 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and enumerator names, layouts and virtual slots of the stand-in types below); the hknp classes are in source files the
// Havok 2014.1.0 SDK does not ship


// src: PDB 1.10.155 (class, members m_sizePaddedTo16, m_filterBits, m_primaryType and m_secondaryType, the constructor): the header of a queued command
class hkCommand
{
public:
    enum PrimaryType
    {
        TYPE_DEBUG_DISPLAY = 0,
        TYPE_PHYSICS_API = 1,
        TYPE_PHYSICS_INTERNAL = 2,
        TYPE_PHYSICS_EVENTS = 3
    };

    hkCommand(PrimaryType primaryType, unsigned short secondaryType, int sizeInBytes)
        : m_sizePaddedTo16(static_cast<unsigned short>((sizeInBytes + 15) & ~15)), m_filterBits(0), m_primaryType(static_cast<unsigned char>(primaryType)), m_secondaryType(secondaryType)
    {
    }

    unsigned short m_sizePaddedTo16;
    unsigned char m_filterBits;
    unsigned char m_primaryType;
    unsigned short m_secondaryType;
};

// src: PDB 1.10.155 (struct, the event type enumeration with its first enumerator, the constructor)
struct hknpEvent : public hkCommand
{
    enum EventType
    {
        TRIGGER = 0
    };

    hknpEvent(EventType type, int sizeInBytes) : hkCommand(TYPE_PHYSICS_EVENTS, static_cast<unsigned short>(type), sizeInBytes) {}
};

// src: PDB 1.10.155 (struct, member m_bodyIds, the constructor)
struct hknpBinaryBodyEvent : public hknpEvent
{
    hknpBinaryBodyEvent(EventType type, int sizeInBytes, hknpBodyId bodyIdA, hknpBodyId bodyIdB) : hknpEvent(type, sizeInBytes)
    {
        m_bodyIds[0] = bodyIdA;
        m_bodyIds[1] = bodyIdB;
    }

    hknpBodyId m_bodyIds[2];
};

// src: PDB 1.10.155 (struct, enumerations Source and Status, members m_source, m_status and m_shapeKeys, the constructor)
struct hknpTriggerEvent : public hknpBinaryBodyEvent
{
    enum Source
    {
        SOURCE_BROAD_PHASE = 0,
        SOURCE_NARROW_PHASE = 1,
        SOURCE_CONTACT_SOLVER = 2
    };

    enum Status
    {
        STATUS_ENTERED = 0,
        STATUS_EXITED = 1,
        STATUS_UPDATED = 2
    };

    hknpTriggerEvent(hknpBodyId bodyIdA, unsigned int shapeKeyA, hknpBodyId bodyIdB, unsigned int shapeKeyB, Source source, Status status)
        : hknpBinaryBodyEvent(TRIGGER, sizeof(hknpTriggerEvent), bodyIdA, bodyIdB), m_source(static_cast<unsigned char>(source)), m_status(static_cast<unsigned char>(status))
    {
        m_shapeKeys[0] = shapeKeyA;
        m_shapeKeys[1] = shapeKeyB;
    }

    unsigned char m_source;
    unsigned char m_status;
    unsigned int m_shapeKeys[2];
};

// src: PDB 1.10.155 (class, the command writer's exec slot): the stream the physics threads queue their commands into
class hkBlockStreamCommandWriter
{
public:
    virtual ~hkBlockStreamCommandWriter();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void exec(const hkCommand& command);

    unsigned char unknown008b[0x30];
};

// src: PDB 1.10.155 (class, member m_commandWriter)
class hknpSimulationThreadContext
{
public:
    unsigned char unknown000[0x3a0];
    hkBlockStreamCommandWriter* m_commandWriter;
    unsigned char unknown3a8[0x38];
};





// src: PDB 1.10.155 (struct, members m_qualityFlagsOrTriggerFlags and m_manifoldSolverInfo with its flags byte, the two enumerations)
struct hknpManifoldCollisionCache
{
    enum QualityFlag
    {
        CUSTOM_NO_SHAPE_KEY_IN_CACHE = 0x4000
    };

    enum SolverFlag
    {
        WAS_TRIGGER_ENTERED = 8,
        WAS_TRIGGER_PENETRATING = 0x10
    };

    unsigned char unknown000[0xe];
    unsigned short m_qualityFlagsOrTriggerFlags;
    unsigned char getClassType[0x13];
    unsigned char m_solverFlags;
    unsigned char unknown024[0x2c];
};


class hknpTriggerModifier : public hknpModifier
{
public:
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA,
                                           const hknpCdBodyBase& cdBodyB, hknpManifoldCollisionCache* cache, hknpCollisionCacheDestructReason::Enum reason);
};

void hknpTriggerModifier::manifoldDestroyedCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA,
                                                    const hknpCdBodyBase& cdBodyB, hknpManifoldCollisionCache* cache, hknpCollisionCacheDestructReason::Enum reason)
{
    if (cache->m_solverFlags & hknpManifoldCollisionCache::WAS_TRIGGER_ENTERED)
    {
        const unsigned int keyB = (cache->m_qualityFlagsOrTriggerFlags & hknpManifoldCollisionCache::CUSTOM_NO_SHAPE_KEY_IN_CACHE) ? 0xffffffff : cdBodyB.m_shapeKey;
        const unsigned int keyA = (cache->m_qualityFlagsOrTriggerFlags & hknpManifoldCollisionCache::CUSTOM_NO_SHAPE_KEY_IN_CACHE) ? 0xffffffff : cdBodyA.m_shapeKey;

        hknpTriggerEvent event(cdBodyA.m_body->m_id, keyA, cdBodyB.m_body->m_id, keyB, hknpTriggerEvent::SOURCE_NARROW_PHASE, hknpTriggerEvent::STATUS_EXITED);
        tl.m_commandWriter->exec(event);
    }

    cache->m_solverFlags &= ~(hknpManifoldCollisionCache::WAS_TRIGGER_ENTERED | hknpManifoldCollisionCache::WAS_TRIGGER_PENETRATING);
}
}   // namespace ns_hknpTriggerModifier_manifoldDestroyedCallback

// @f4 0x14177eca0  Havok/physics/physics/dynamics/modifier/trigger/hknpTriggerModifier.cpp:191
extern uint64_t hknpContactJacobianUtil_accessPointEffectiveMass(uint32_t, uint64_t, uint32_t);

void hknpTriggerModifier_postContactJacobianSetup(uint64_t self,int64_t tl,uint64_t solverInfo,uint64_t cdBodyA,uint64_t cdBodyB,uint64_t cache,int * manifold,uint64_t jac)
{
  uint32_t *value1;
  int index;

  index = 0;
  if (0 < *manifold) {
    do {
      value1 = (uint32_t *)hknpContactJacobianUtil_accessPointEffectiveMass((uint32_t)(*(uint32_t *)(tl + 0x40)), (uint64_t)(jac), (uint32_t)(index));
      index = index + 1;
      *value1 = 0x3f800000;
    } while (index < *manifold);
  }
  return;
}

// @f4 0x14177ed10  Havok/physics/physics/dynamics/modifier/trigger/hknpTriggerModifier.cpp:208
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpTriggerModifier_postContactSolve {
// src: PC_PDB_2019 0x14177ed10

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct hknpContactJacobian;


struct hknpBodyIdBaseDiscriminant {};


struct hknpMaterialIdBaseDiscriminant {};


class hkCommand
{
public:
    enum PrimaryType {};
    unsigned short m_sizePaddedTo16;
    unsigned char m_filterBits;
    hkEnum<hkCommand::PrimaryType, unsigned char> m_primaryType;
    unsigned short m_secondaryType;
};

class hkSecondaryCommandDispatcher : public hkReferencedObject
{
public:
};

class hkBlockStreamCommandWriter : public hkSecondaryCommandDispatcher
{
public:
    virtual void sendCommand(const hkCommand& cmd) = 0;
};

struct hknpValidateTriggerEventCommand : public hkCommand
{
    hknpValidateTriggerEventCommand()
    {
        m_sizePaddedTo16 = sizeof(hknpValidateTriggerEventCommand);
        m_filterBits = 0;
        m_primaryType = static_cast<hkCommand::PrimaryType>(2);
        m_secondaryType = 2;
    }

    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
    const hknpContactJacobian* m_contactJacobian;
    unsigned char m_manifoldIndex;
    unsigned char m_solverType;
    unsigned short unk1a;
    unsigned int unk1c;
};

struct hknpTriggerEvent : public hkCommand
{
    hknpTriggerEvent()
    {
        m_sizePaddedTo16 = sizeof(hknpTriggerEvent);
        m_filterBits = 0;
        m_primaryType = static_cast<hkCommand::PrimaryType>(3);
        m_secondaryType = 0;
        m_eventType = 2;
        m_status = 1;
    }

    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
    unsigned char m_eventType;
    unsigned char m_status;
    unsigned short unk12;
    unsigned int m_shapeKeyA;
    unsigned int m_shapeKeyB;
    unsigned int unk1c;
};





namespace hkcdGsk {
    struct Cache
    {
        unsigned char m_vtx0;
        unsigned char m_vtx1;
        unsigned char m_vtx2;
        unsigned char m_vtx3;
        unsigned char m_dimAb;
    };
}




struct hknpInplaceTriangleShape
{
    __m128 m_vec00; __m128 m_vec01; __m128 m_vec02; __m128 m_vec03;
    __m128 m_vec04; __m128 m_vec05; __m128 m_vec06; __m128 m_vec07;
    __m128 m_vec08; __m128 m_vec09; __m128 m_vec10; __m128 m_vec11;
    __m128 m_vec12; __m128 m_vec13; __m128 m_vec14;
};

struct hkBlockStreamCommandPlaceholder
{
    __m128 m_blk00; __m128 m_blk01; __m128 m_blk02; __m128 m_blk03;
    __m128 m_blk04; __m128 m_blk05; __m128 m_blk06; __m128 m_blk07;
    __m128 m_blk08; __m128 m_blk09; __m128 m_blk10; __m128 m_blk11;
    __m128 m_blk12; __m128 m_blk13; __m128 m_blk14; __m128 m_blk15;
};

class hknpWorld;
class hknpBodyQuality;
class hknpMaterial;
class hknpMotionProperties;
class hknpModifierManager;
class hknpShapeTagCodec;
class hknpDeactivationThreadData;
class hknpSolverStepInfo;
class hknpDeactivationStepInfo;
class hknpSpaceSplitterData;
class hknpSimulationThreadContext
{
public:
    hknpWorld* m_world;
    const hknpBodyQuality* m_qualities;
    unsigned int m_numQualities;
    const hknpMaterial* m_materials;
    unsigned int m_numMaterials;
    const hknpMotionProperties* m_motionProperties;
    hknpModifierManager* m_modifierManager;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpContactSolverType::Enum m_contactSolverType;
    unsigned int unk044;
    unsigned __int64 unk048;
    hknpInplaceTriangleShape m_triangleShapePrototype0;
    hknpInplaceTriangleShape m_triangleShapePrototype1;
    void* m_triangleShapePrototypePtr0;
    void* m_triangleShapePrototypePtr1;
    hknpDeactivationThreadData* m_deactivationData;
    hknpSolverStepInfo* m_solverStepInfo;
    hknpDeactivationStepInfo* m_deactivationStepInfo;
    void* m_cellIdxToGlobalSolverId;
    hknpSpaceSplitterData* m_spaceSplitterData;
    bool m_useHeapMemoryForJacobians;
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;
    hkThreadLocalBlockStreamAllocator* m_jacobianAllocator;
    void* m_jacInjector0;
    void* m_jacInjector1;
    void* m_jacInjector2;
    hkBlockStreamCommandPlaceholder m_commandBlockStream;
    hkPadSpu<hkBlockStreamCommandWriter*> m_commandWriter;
};

namespace hknpContactJacobianUtil
{
    unsigned int getShapeKeyA(hknpContactSolverType::Enum solverType, const hknpContactJacobian* jac);
    unsigned int getShapeKeyB(hknpContactSolverType::Enum solverType, const hknpContactJacobian* jac);
}

hknpBodyId hknpContactJacobianUtil_getBodyIdA(hknpContactSolverType::Enum solverType, const hknpContactJacobian* jac);
hknpBodyId hknpContactJacobianUtil_getBodyIdB(hknpContactSolverType::Enum solverType, const hknpContactJacobian* jac);

class hknpModifier
{
public:
    struct ContactSolverCallbackInput
    {
        const hknpContactJacobian* m_contactJacobian;
        const hknpContactJacobian* m_contactJacobianInMainMemory;
        hknpManifoldCollisionCache* m_collisionCache;
        int m_manifoldIndex;
        unsigned int m_wasImpulseClipped;
    };

    virtual ~hknpModifier();
};

class hknpTriggerModifier : public hknpModifier
{
public:
    virtual void postContactSolve(
        const hknpSimulationThreadContext& tl,
        const hknpModifier::ContactSolverCallbackInput& input,
        const hkVector4f& contactImpulses,
        float frictionFactor);
};

void hknpTriggerModifier::postContactSolve(
    const hknpSimulationThreadContext& tl,
    const hknpModifier::ContactSolverCallbackInput& input,
    const hkVector4f& contactImpulses,
    float frictionFactor)
{
    hknpManifoldCollisionCache* cache = input.m_collisionCache;

    hknpBodyId bodyIdA = hknpContactJacobianUtil_getBodyIdA(tl.m_contactSolverType, input.m_contactJacobian);
    hknpBodyId bodyIdB = hknpContactJacobianUtil_getBodyIdB(tl.m_contactSolverType, input.m_contactJacobian);

    unsigned int shapeKeyA = hknpContactJacobianUtil::getShapeKeyA(tl.m_contactSolverType, input.m_contactJacobian);
    unsigned int shapeKeyB = hknpContactJacobianUtil::getShapeKeyB(tl.m_contactSolverType, input.m_contactJacobian);

    const unsigned char flags = cache->m_manifoldSolverInfo.m_flags.get();
    const unsigned char wasEnterEventRaised = flags & 0x10;
    const unsigned char isInside = flags & 8;

    if (!isInside && input.m_wasImpulseClipped)
    {
        hknpValidateTriggerEventCommand command;
        command.m_bodyIdA = bodyIdA;
        command.m_bodyIdB = bodyIdB;
        command.m_contactJacobian = input.m_contactJacobian;
        command.m_manifoldIndex = static_cast<unsigned char>(input.m_manifoldIndex);
        command.m_solverType = static_cast<unsigned char>(tl.m_contactSolverType);
        tl.m_commandWriter->sendCommand(command);
    }
    else if (isInside && !input.m_wasImpulseClipped && !wasEnterEventRaised)
    {
        hknpTriggerEvent event;
        event.m_bodyIdA = bodyIdA;
        event.m_bodyIdB = bodyIdB;
        event.m_shapeKeyA = shapeKeyA;
        event.m_shapeKeyB = shapeKeyB;
        tl.m_commandWriter->sendCommand(event);
        cache->m_manifoldSolverInfo.m_flags.clear(0x18);
    }

    cache = input.m_collisionCache;
    cache->m_contactJacobianBlock = 0;
    cache->m_contactJacobianOffset = 0;
}
}   // namespace ns_hknpTriggerModifier_postContactSolve
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
