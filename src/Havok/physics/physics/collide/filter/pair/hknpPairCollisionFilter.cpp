// Functions of Havok/physics/physics/collide/filter/pair/hknpPairCollisionFilter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <type_traits>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "shared/hknpBroadPhase.h"
#include "shared/hknpSimulation.h"
#include "shared/hknpQueryFilterData.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hkPrimaryCommandDispatcher.h"
#include "types/hkSecondaryCommandDispatcher.h"
#include "types/hknpActionManager.h"
#include "types/hknpCollisionCacheManager.h"
#include "types/hknpCollisionDispatcher.h"
#include "types/hknpCollisionQueryDispatcherBase.h"
#include "types/hknpConstraintAtomSolver.h"
#include "types/hknpContactConstraintSolver.h"
#include "types/hknpDeactivationManager.h"
#include "types/hknpEventDispatcher.h"
#include "types/hknpInternalCommandProcessor.h"
#include "types/hknpMaterialLibrary.h"
#include "types/hknpMotionPropertiesLibrary.h"
#include "types/hknpNullShapeTagCodec.h"
#include "types/hknpPostCollideTask.h"
#include "types/hknpPostSolveTask.h"
#include "types/hknpShapeTagCodec.h"
#include "types/hknpSimulationContext.h"
#include "types/hknpSpaceSplitter.h"

// @f4 0x1418ebb10  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:823
int hkMath_max2_int_int_hknpPairCollisionFilter(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}

// @f4 0x1418ebb20  Havok/physics/physics/collide/filter/pair/hknpPairCollisionFilter.cpp:24
namespace ns_hknpPairCollisionFilter_ctor_hknpCollisionFilter {
// src: PC_PDB_2019 0x1418ebb20



class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type
    {
        TYPE_PAIR = 3
    };

    unsigned char m_type;
    char m_pad[7];

    inline hknpCollisionFilter(Type type) throw()
        : m_type((unsigned char)type)
    {
    }

    virtual ~hknpCollisionFilter() {}
};

template <typename Key, typename Value, typename Ops = void, typename Alloc = void>
class hkMap
{
public:
    void* m_table;
    int m_numElems;
    int m_hashMod;

    inline hkMap() throw()
        : m_table(0), m_numElems(0), m_hashMod(-1)
    {
    }
};


class hknpPairCollisionFilter : public hknpCollisionFilter
{
public:
    struct Key {};
    struct MapOperations {};

    hkMap<Key, unsigned int, MapOperations> m_disabledPairs;
    hkRefPtr<const hknpCollisionFilter> m_childFilter;

    hknpPairCollisionFilter(const hknpCollisionFilter* childFilter);
    virtual ~hknpPairCollisionFilter();
};

// src: PC_PDB_2019 0x1418ebb20
hknpPairCollisionFilter::hknpPairCollisionFilter(const hknpCollisionFilter* childFilter)
    : hknpCollisionFilter(TYPE_PAIR),
      m_disabledPairs(),
      m_childFilter(childFilter)
{
}
}   // namespace ns_hknpPairCollisionFilter_ctor_hknpCollisionFilter

// @f4 0x1418ebb90  Havok/physics/physics/collide/filter/pair/hknpPairCollisionFilter.cpp:31
namespace ns_hknpPairCollisionFilter_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x1418ebb90 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class hknpCollisionFilter
{
public:
    virtual ~hknpCollisionFilter();

    uint8_t pad08[0x10];
};

struct hkMap_hknpPairCollisionFilter_Key_unsigned_int_h_335d
{
    hkMap_hknpPairCollisionFilter_Key_unsigned_int_h_335d() : unk00(0), unk08(0), unk0C((uint32_t)0xffffffff) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hknpPairCollisionFilter : public hknpCollisionFilter
{
public:
    hknpPairCollisionFilter(hkFinishLoadedObjectFlag);

    hkMap_hknpPairCollisionFilter_Key_unsigned_int_h_335d m_disabledPairs;   // 18 hkMap<hknpPairCollisionFilter::Key,unsigned int,hknpPairCollisionFilter::MapOperations,hkContainerHeapAllocator>
    uint8_t m_childFilter[0x8];   // 28 hkRefPtr<hknpCollisionFilter const >
};

hknpPairCollisionFilter::hknpPairCollisionFilter(hkFinishLoadedObjectFlag flag)
    : m_disabledPairs()
{
}
}   // namespace ns_hknpPairCollisionFilter_ctor_hkFinishLoadedObjectFlag

// @f4 0x1418ebbc0  Havok/physics/physics/collide/filter/pair/hknpPairCollisionFilter.cpp:36
namespace ns_hknpPairCollisionFilter_disableCollisionsBetween {
// src: PC_PDB_2019 0x1418ebbc0


// The heap allocator interface; only the address of the global instance is used here.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


// The pair filter's base: a reference-counted object.
class hknpCollisionFilter
{
public:
    virtual ~hknpCollisionFilter();

    unsigned short m_refCount;          // +0x08
    unsigned short m_memSize;           // +0x0a
    unsigned int m_filterFlags;         // +0x0c
    unsigned __int64 m_userData;        // +0x10
};

// A body as stored in the world's body array; only the fields this function reads are named.
class hknpBody
{
public:
    hknpBodyId m_id;                    // +0x00
    unsigned int m_flags;               // +0x04
    unsigned char m_motionState[0x38];  // +0x08
    unsigned char m_cacheFlags;         // +0x40
    unsigned char m_shapeState[0x3b];   // +0x41
    short m_cachedPriority;             // +0x7c
    unsigned char m_trailingState[0x12];// +0x7e
};

class hknpBodyManager
{
public:
    unsigned char m_pad00[0x10];        // +0x00
    hkArray<hknpBody> m_bodies;         // +0x10
};


class hknpWorld
{
public:
    virtual ~hknpWorld();

    unsigned int m_referenceCount;              // +0x08
    unsigned int m_referenceFlags;              // +0x0c
    hknpBodyManager m_bodyManager;              // +0x10
    unsigned char m_otherState[0x690 - 0x30];   // +0x30
    hknpThreadSafetyCheck m_threadSafetyCheck;  // +0x690

    void rebuildBodyCollisionCaches(hknpBodyId bodyId);
};

// The map's base: only the two lookups this function performs are declared.
template <typename KEY, typename VALUE, typename OPS>
class hkMapBase
{
public:
    VALUE getWithDefault(KEY key, VALUE defaultValue) const;
    VALUE insert(hkMemoryAllocator& allocator, KEY key, VALUE value);
};

class hknpPairCollisionFilter : public hknpCollisionFilter
{
public:
    struct Key
    {
        Key(hknpBodyId bodyA, hknpBodyId bodyB)
        {
            if (bodyA.m_value < bodyB.m_value)
            {
                m_bodyA = bodyA;
                m_bodyB = bodyB;
            }
            else
            {
                m_bodyA = bodyB;
                m_bodyB = bodyA;
            }
        }

        hknpBodyId m_bodyA;             // +0x00
        hknpBodyId m_bodyB;             // +0x04
    };

    struct MapOperations
    {
    };

    int disableCollisionsBetween(hknpWorld* world, hknpBodyId bodyIdA, hknpBodyId bodyIdB);

    hkMapBase<Key, unsigned int, MapOperations> m_disabledPairs;   // +0x18
};

// Two body priorities compared through their bit patterns, which keep the same order.
union BodyPriority
{
    int m_bits;
    float m_value;
};

int hknpPairCollisionFilter::disableCollisionsBetween(hknpWorld* world, hknpBodyId bodyIdA, hknpBodyId bodyIdB)
{
    Key key(bodyIdA, bodyIdB);

    unsigned __int64 count = m_disabledPairs.getWithDefault(key, 0);
    m_disabledPairs.insert(hkContainerHeapAllocator_s_alloc, key, (unsigned int)count + 1);

    int indexA = bodyIdA.m_value;
    world->m_threadSafetyCheck.acquireReadAccess();
    hknpBody* bodyA = &world->m_bodyManager.m_bodies[indexA];
    world->m_threadSafetyCheck.releaseReadAccess();

    int indexB = bodyIdB.m_value;
    world->m_threadSafetyCheck.acquireReadAccess();
    hknpBody* bodyB = &world->m_bodyManager.m_bodies[indexB];
    world->m_threadSafetyCheck.releaseReadAccess();

    hknpBodyId rebuiltId;
    if ((bodyA->m_cacheFlags & 2) == 0)
    {
        rebuiltId = bodyIdB;
    }
    else
    {
        rebuiltId = bodyIdA;
        if (bodyB->m_cacheFlags & 2)
        {
            BodyPriority priorityA;
            BodyPriority priorityB;
            priorityB.m_bits = bodyB->m_cachedPriority << 16;
            priorityA.m_bits = bodyA->m_cachedPriority << 16;
            if (priorityA.m_value > priorityB.m_value)
                rebuiltId = bodyIdB;
        }
    }

    world->rebuildBodyCollisionCaches(rebuiltId);
    return (int)count + 1;
}
}   // namespace ns_hknpPairCollisionFilter_disableCollisionsBetween

// @f4 0x1418ebcd0  Havok/physics/physics/collide/filter/pair/hknpPairCollisionFilter.cpp:70
namespace ns_hknpPairCollisionFilter_enableCollisionsBetween {
class hknpWorld;

// src: PC_PDB_2019, hknpBodyId base and invalid value
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
    int getIndex() const { return static_cast<int>(m_value); }
};

// src: PC_PDB_2019, forceBodyPairCollisions parameter
struct hknpBodyIdPair
{
    hknpBodyIdPair(const hknpBodyId& bodyIdA, const hknpBodyId& bodyIdB) :
        m_bodyIdA(bodyIdA), m_bodyIdB(bodyIdB)
    {
    }

    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
};

// src: reasoned names for the body transform and allocation flags
class hknpBody
{
public:
    enum FlagsEnum
    {
        IS_STATIC = 1,
        IS_DYNAMIC = 2
    };

    hkTransform m_transform;
    hkFlags<FlagsEnum, hkUint32> m_flags;
    std::aligned_storage<76, 4>::type m_collisionData;
};

class hknpBodyManager
{
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        const int index = bodyId.getIndex();
        return bodyId.isValid() &&
               static_cast<hkUint32>(index) < static_cast<hkUint32>(m_bodies.getCapacity()) &&
               m_bodies[index].m_flags.anyIsSet(hknpBody::IS_STATIC | hknpBody::IS_DYNAMIC);
    }

private:
    // src: reasoned names for body storage and bookkeeping
    std::aligned_storage<16, 8>::type m_storageAllocator;
    hkArray<hknpBody> m_bodies;
    std::aligned_storage<168, 8>::type m_bodyBookkeeping;
};

// src: PC_PDB_2019 0x1414b2500, 0x1414b2640
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    // src: reasoned name for a scoped read-access guard
    class ReadAccess
    {
    public:
        explicit __forceinline ReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
        {
            m_check.acquireReadAccess();
        }

        __forceinline ~ReadAccess()
        {
            m_check.releaseReadAccess();
        }

    private:
        hknpThreadSafetyCheck& m_check;
    };

private:
    std::aligned_storage<64, 8>::type m_state;
};

class hknpBodyQualityLibrary;

class hknpSolverVelocity;
class hknpSolverSumVelocity;

// src: PC_PDB_2019, hknpWorld member layout
class hknpWorld : public hkReferencedObject
{
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::ReadAccess readAccess(m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    void forceBodyPairCollisions(hknpBodyIdPair* pairs, int numPairs);

private:
    hknpBodyManager m_bodyManager;
    std::aligned_storage<72, 8>::type m_motionManager;
    std::aligned_storage<48, 8>::type m_constraintManager;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    std::aligned_storage<96, 16>::type m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager* m_collisionCacheManager;
    hknpCollisionDispatcher* m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    std::aligned_storage<256, 8>::type m_lastFrameContactData;
    std::aligned_storage<4, 4>::type m_contactSolverType;
    hknpContactConstraintSolver* m_contactSolver;
    hknpConstraintAtomSolver* m_constraintAtomSolver;
    std::aligned_storage<320, 16>::type m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    std::aligned_storage<232, 8>::type m_signals;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    unsigned __int64 m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    std::aligned_storage<24, 8>::type m_dirtyMaterials;
    std::aligned_storage<24, 8>::type m_dirtyQualities;
    std::aligned_storage<40, 8>::type m_shapeManager;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    hknpPostCollideTask* m_postCollideTask;
    hknpPostSolveTask* m_postSolveTask;
    std::aligned_storage<4, 4>::type m_simulationStage;
    hknpSimulationContext* m_simulationContext;
    hknpActionManager* m_actionManager;
    std::aligned_storage<1, 1>::type m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    std::aligned_storage<1, 1>::type m_leavingBroadPhaseBehavior;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

};

// src: PC_PDB_2019, hknpPairCollisionFilter base
class hknpCollisionFilter : public hkReferencedObject
{
protected:
    // src: reasoned name for the enabled collision query mask
    hkUint32 m_enabledQueries;
};

class hknpPairCollisionFilter : public hknpCollisionFilter
{
public:
    int enableCollisionsBetween(hknpWorld* world, hknpBodyId bodyIdA, hknpBodyId bodyIdB);

private:
    // src: PC_PDB_2019, disabled-pair map key and operations
    struct Key
    {
        hknpBodyId m_bodyIdA;
        hknpBodyId m_bodyIdB;

        Key(const hknpBodyId& bodyIdA, const hknpBodyId& bodyIdB)
        {
            if (bodyIdA < bodyIdB)
            {
                m_bodyIdA = bodyIdA;
                m_bodyIdB = bodyIdB;
            }
            else
            {
                m_bodyIdA = bodyIdB;
                m_bodyIdB = bodyIdA;
            }
        }
    };

    struct MapOperations;

    hkMap<Key, hkUint32, MapOperations> m_disabledPairs;
    hkRefPtr<const hknpCollisionFilter> m_childFilter;
};

// src: PC_PDB_2019 0x1418ebcd0
int hknpPairCollisionFilter::enableCollisionsBetween(hknpWorld* world, hknpBodyId bodyIdA, hknpBodyId bodyIdB)
{
    Key key(bodyIdA, bodyIdB);
    hkUint32 count = m_disabledPairs.getWithDefault(key, 0);
    if (count == 0)
    {
        return 0;
    }

    --count;
    if (count != 0)
    {
        m_disabledPairs.insert(key, count);
    }
    else
    {
        m_disabledPairs.remove(key);
        if (world->isBodyValid(bodyIdA) && world->isBodyValid(bodyIdB))
        {
            hknpBodyIdPair bodyPair(bodyIdA, bodyIdB);
            world->forceBodyPairCollisions(&bodyPair, 1);
        }
    }
    return static_cast<int>(count);
}
}   // namespace ns_hknpPairCollisionFilter_enableCollisionsBetween

// @f4 0x1418ebe40  Havok/physics/physics/collide/filter/pair/hknpPairCollisionFilter.cpp:107
namespace ns_hknpPairCollisionFilter_clearAll {
struct hknpPairCollisionFilter;

struct hknpPairCollisionFilter
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    void clearAll();
};

void hkMapBase_clear_hknpPairCollisionFilter(void*);

void hknpPairCollisionFilter::clearAll()
{
    hkMapBase_clear_hknpPairCollisionFilter(&m18);
}
}   // namespace ns_hknpPairCollisionFilter_clearAll

// @f4 0x1418ebf00  Havok/physics/physics/collide/filter/pair/hknpPairCollisionFilter.cpp:139
namespace ns_hknpPairCollisionFilter_isCollisionEnabled_uchar {
namespace hknpCollisionQueryType
{
	enum Enum
	{
		kDefault = 0
	};
}

class hknpCollisionFilter
{
public:
	virtual void VirtualSlot0();
	virtual void VirtualSlot1();
	virtual void VirtualSlot2();
	virtual void VirtualSlot3();
	virtual void VirtualSlot4();
	virtual void VirtualSlot5();
	virtual void VirtualSlot6();
	virtual void VirtualSlot7();
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char layerIndex) const;
};

class hknpPairCollisionFilter : public hknpCollisionFilter
{
public:
	uint64_t unk008;
	uint64_t unk010;
	uint64_t m_disabledPairs[2];
	const hknpCollisionFilter* m_childFilter;	// 0x28

	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char layerIndex) const;
};

// src: PC_PDB_2019 0x1418ebf00
bool hknpPairCollisionFilter::isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char layerIndex) const
{
	if (m_childFilter && !m_childFilter->isCollisionEnabled(queryType, layerIndex))
		return false;
	return true;
}
}   // namespace ns_hknpPairCollisionFilter_isCollisionEnabled_uchar

// @f4 0x1418ebf30  Havok/physics/physics/collide/filter/pair/hknpPairCollisionFilter.cpp:148
namespace ns_hknpPairCollisionFilter_isCollisionEnabled_hknpCollisionQueryType_hknpBodyId {
struct hknpBodyId { uint32_t m_serialAndIndex; };
struct hknpCollisionQueryType { enum Enum { QUERY_DEFAULT }; };

class hknpCollisionFilter
{
public:
    virtual ~hknpCollisionFilter();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void filterBodyPairs();
    virtual void v5();
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId bodyIdA, hknpBodyId bodyIdB) const;
    char base[16];
};

class Dummy;


class hknpPairCollisionFilter : public hknpCollisionFilter
{
public:
    struct Key { uint32_t m_a; uint32_t m_b; };
    struct MapOperations {};
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId bodyIdA, hknpBodyId bodyIdB) const;
    hkMapBase<Key, unsigned int, MapOperations> m_disabledPairs;  // 0x18
    hknpCollisionFilter* m_childFilter;                                                   // 0x28
};

// src: PC_PDB_2019 0x1418ebf30
bool hknpPairCollisionFilter::isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId bodyIdA, hknpBodyId bodyIdB) const
{
    if (m_childFilter && !m_childFilter->isCollisionEnabled(queryType, bodyIdA, bodyIdB))
        return false;
    Key key;
    if (bodyIdA.m_serialAndIndex < bodyIdB.m_serialAndIndex) { key.m_a = bodyIdA.m_serialAndIndex; key.m_b = bodyIdB.m_serialAndIndex; }
    else { key.m_a = bodyIdB.m_serialAndIndex; key.m_b = bodyIdA.m_serialAndIndex; }
    return !m_disabledPairs.isValid(m_disabledPairs.findKey(key));
}
}   // namespace ns_hknpPairCollisionFilter_isCollisionEnabled_hknpCollisionQueryType_hknpBodyId

// @f4 0x1418ebfa0  Havok/physics/physics/collide/filter/pair/hknpPairCollisionFilter.cpp:167
namespace ns_hknpPairCollisionFilter_isCollisionEnabled_hknpQueryFilterData {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hknpCollisionQueryType
{
    enum Enum
    {
    };
};



class hknpCollisionFilter;
struct hknpPairCollisionFilter
{
    uint8_t unknown000[0x28];
    hknpCollisionFilter* m_childFilter_m_pntr;
};

struct hknpCollisionFilter
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThisReferencedObject() = 0;
    virtual void filterBodyPairs() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual bool unknown038() = 0;
};

bool hknpPairCollisionFilter_isCollisionEnabled_hknpQueryFilterData(const hknpPairCollisionFilter* object, hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& queryFilterData, const hknpBody& body)
{
    hknpCollisionFilter* callback = (hknpCollisionFilter*)object->m_childFilter_m_pntr;
    if (callback != NULL)
    {
        if (!callback->unknown038())
        {
            return false;
        }
    }
    return true;
}
}   // namespace ns_hknpPairCollisionFilter_isCollisionEnabled_hknpQueryFilterData

// @f4 0x1418ebfd0  Havok/physics/physics/collide/filter/pair/hknpPairCollisionFilter.cpp:179
namespace ns_hknpPairCollisionFilter_isCollisionEnabled_bool {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hknpCollisionQueryType
{
    enum Enum;
}

struct hknpCollisionFilter
{
    struct FilterInput
    {
        uint8_t unknown000[0x40];
    };

    virtual void unknown000();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void filterBodyPairs();
    virtual bool unknown028(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB, const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpPairCollisionFilter
{
    uint8_t unknown000[0x28];
    const hknpCollisionFilter* childFilter;
};

bool hknpPairCollisionFilter_isCollisionEnabled_bool(const hknpPairCollisionFilter* object, hknpCollisionQueryType::Enum queryType, bool targetShapeIsB, const hknpCollisionFilter::FilterInput& shapeInputA, const hknpCollisionFilter::FilterInput& shapeInputB)
{
    const hknpCollisionFilter* child = object->childFilter;
    if (child != NULL)
    {
        if (!child->unknown028(queryType, targetShapeIsB, shapeInputA, shapeInputB))
            return false;
    }
    return true;
}
}   // namespace ns_hknpPairCollisionFilter_isCollisionEnabled_bool

// @f4 0x1418ec010  Havok/common/base/container/pointermap/hkMap.h:215
namespace ns_hkMap_ctor_hknpPairCollisionFilter {
extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_reserve_hknpPairCollisionFilter(void* self, const char* name, uint32_t length);

struct State
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
};

State* hkMap_ctor_hknpPairCollisionFilter(State* self, uint32_t nelem)
{
    self->unk0C = 0xffffffff;
    self->unk00 = 0;
    self->unk08 = 0;

    if (nelem != 0)
        hkMapBase_reserve_hknpPairCollisionFilter(self, &hkContainerHeapAllocator_s_alloc, nelem);

    return self;
}
}   // namespace ns_hkMap_ctor_hknpPairCollisionFilter

// @f4 0x1418ec060  Havok/common/base/container/pointermap/hkMap.cxx:33
void hkMapBase_init_hknpPairCollisionFilter(void*);

void* hkMapBase_ctor_hknpPairCollisionFilter(void* apArg1)
{
    hkMapBase_init_hknpPairCollisionFilter(apArg1);
    return apArg1;
}

// @f4 0x1418ec120  Havok/common/base/container/pointermap/hkMap.cxx:81
struct Obj
{
    void hkMapBase_dtor_hknpPairCollisionFilter();
};

void Obj::hkMapBase_dtor_hknpPairCollisionFilter()
{
}

// @f4 0x1418ec130  Havok/common/base/container/pointermap/hkMap.h:57
namespace ns_hkMapBase_operator_new_hknpPairCollisionFilter {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




void* hkMapBase_operator_new_hknpPairCollisionFilter()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkMapBase_operator_new_hknpPairCollisionFilter

// @f4 0x1418ec180  Havok/common/base/container/pointermap/hkMap.h:57
namespace ns_hkMapBase_operator_delete_hknpPairCollisionFilter {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkMapBase_operator_delete_hknpPairCollisionFilter(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkMapBase_operator_delete_hknpPairCollisionFilter

// @f4 0x1418ec1c0  Havok/physics/physics/collide/filter/pair/hknpPairCollisionFilter.h:59
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpPairCollisionFilter_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1418ec240
namespace ns_hknpPairCollisionFilter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpPairCollisionFilter_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpPairCollisionFilter_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpPairCollisionFilter_scalar_deleting_dtor

// @f4 0x1418ec2c0  Havok/physics/physics/collide/filter/pair/hknpPairCollisionFilter.inl:26
namespace ns_hknpPairCollisionFilter_isCollisionEnabled_hknpBodyId {
struct hknpBodyId
{
    uint32_t value;
};

struct hknpPairCollisionFilterKey
{
    uint32_t bodyIdA;
    uint32_t bodyIdB;
};

struct hknpPairCollisionFilterMap
{
    uint8_t pad00[0x0c];
    int32_t count;
};

struct hknpCollisionFilter
{
    uint8_t pad00[0x18];
};

struct hknpMapDummy;

hknpMapDummy* hkMapBase_findKey_hknpPairCollisionFilter(const hknpPairCollisionFilterMap* map, uint64_t key);

class hknpPairCollisionFilter : public hknpCollisionFilter
{
public:
    bool _isCollisionEnabled(hknpBodyId bodyIdA, hknpBodyId bodyIdB) const;

private:
    hknpPairCollisionFilterMap m_disabledPairs;
    uint8_t pad28[0x10];
};

// src: PC_PDB_2019 0x1418ec2c0
bool hknpPairCollisionFilter::_isCollisionEnabled(hknpBodyId bodyIdA, hknpBodyId bodyIdB) const
{
    hknpPairCollisionFilterKey key;
    if (bodyIdA.value < bodyIdB.value) {
        key.bodyIdA = bodyIdA.value;
        key.bodyIdB = bodyIdB.value;
    }
    else {
        key.bodyIdA = bodyIdB.value;
        key.bodyIdB = bodyIdA.value;
    }
    const hknpPairCollisionFilterMap* map = &m_disabledPairs;
    return (int32_t)hkMapBase_findKey_hknpPairCollisionFilter(map, *(uint64_t*)&key) > map->count;
}
}   // namespace ns_hknpPairCollisionFilter_isCollisionEnabled_hknpBodyId

// @f4 0x1418ec320  Havok/common/base/container/pointermap/hkMap.cxx:56
namespace ns_hkMapBase_clear_hknpPairCollisionFilter {
struct Object
{
    void* data;
    uint32_t flags;
    uint32_t count;
};

void hkMapBase_clear_hknpPairCollisionFilter(Object* array)
{
    int32_t count = (int32_t)array->count + 1;
    int64_t remaining = count;
    if (count > 0)
    {
        int32_t offset = 0;
        do
        {
            uint8_t* base = (uint8_t*)array->data;
            offset += 0xc;
            *(int32_t*)(base + offset - 0xc) = 0x7fffffff;
            *(int32_t*)(base + offset - 8) = 0x7fffffff;
            --remaining;
        } while (remaining != 0);
    }
    array->flags &= 0x80000000;
}
}   // namespace ns_hkMapBase_clear_hknpPairCollisionFilter

// @f4 0x1418ec360  Havok/common/base/container/pointermap/hkMap.cxx:67
namespace ns_hkMapBase_clearAndDeallocate_hknpPairCollisionFilter {

struct Buffer {
    void* data;
    uint32_t flags;
    uint32_t count;
};

void hkMapBase_clear_hknpPairCollisionFilter(Buffer* buffer, hkMemoryAllocator* allocator);

void hkMapBase_clearAndDeallocate_hknpPairCollisionFilter(Buffer* buffer, hkMemoryAllocator* alloc)
{
    hkMapBase_clear_hknpPairCollisionFilter(buffer, alloc);
    if ((buffer->flags & 0x80000000u) == 0) {
        uint32_t count = buffer->count;
        alloc->blockFree(buffer->data, (count + 1) * 12);
    }
    buffer->count = 0xffffffff;
    buffer->data = 0;
    buffer->flags = 0;
}
}   // namespace ns_hkMapBase_clearAndDeallocate_hknpPairCollisionFilter

// @f4 0x1418ec510  Havok/common/base/container/pointermap/hkMap.cxx:200
namespace ns_hkMapBase_get_hknpPairCollisionFilter {
// src: Havok 2014.1.0 SDK, Common/Base/Container/PointerMap/hkMap.h and hkMap.cxx,
// Common/Base/Types/hkBaseTypes.h, Common/Base/Types/hkBaseDefs.h

typedef unsigned __int64 hkUlong;




// A private stand-in, cut to what this function uses.
// src: PC_PDB_2019 0x1418ec510 (the class and its nested types, named in the target's map name)
// src: PDB 1.10.155 (class keyword, Key's size)
class hknpPairCollisionFilter
{
public:
    struct Key
    {
        uint8_t unknown000[0x8];
    };

    struct MapOperations;
};

template <typename KEY, typename VAL, typename OPS>
class hkMapBase
{
public:
    typedef class Dummy* Iterator;

    VAL getValue(Iterator it) const;
    hkBool isValid(Iterator it) const;
    // src: PC_PDB_2019 0x1418ec3e0
    Iterator findKey(KEY key) const;
    // src: PC_PDB_2019 0x1418ec510
    hkResult get(KEY key, VAL* out) const;

protected:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

template <typename KEY, typename VAL, typename OPS>
inline VAL hkMapBase<KEY, VAL, OPS>::getValue(Iterator it) const
{
    int i = static_cast<int>(reinterpret_cast<hkUlong>(it));
    return m_elem[i].val;
}

template <typename KEY, typename VAL, typename OPS>
inline hkBool hkMapBase<KEY, VAL, OPS>::isValid(Iterator it) const
{
    int i = static_cast<int>(reinterpret_cast<hkUlong>(it));
    return i <= m_hashMod;
}

// src: PC_PDB_2019 0x1418ec510 (function name)
template <typename KEY, typename VAL, typename OPS>
hkResult hkMapBase<KEY, VAL, OPS>::get(KEY key, VAL* out) const
{
    Iterator it = findKey(key);
    if (isValid(it))
    {
        *out = getValue(it);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

template hkResult hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations>::get(
    hknpPairCollisionFilter::Key key, unsigned int* out) const;
}   // namespace ns_hkMapBase_get_hknpPairCollisionFilter

// @f4 0x1418ec720  Havok/common/base/container/pointermap/hkMap.h:125
namespace ns_hkMapBase_hasKey_hknpPairCollisionFilter {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};

int hkMapBase_findKey_hknpPairCollisionFilter(void*, void*, void*);

void* hkMapBase_hasKey_hknpPairCollisionFilter(Object* apArg1, Object2* apArg2, void* key)
{
    apArg2->m0 = (hkMapBase_findKey_hknpPairCollisionFilter(apArg1, key, key) <= apArg1->mc);
    return apArg2;
}
}   // namespace ns_hkMapBase_hasKey_hknpPairCollisionFilter

// @f4 0x1418ec770  Havok/common/base/container/pointermap/hkMap.cxx:39
namespace ns_hkMapBase_init_hknpPairCollisionFilter {
class hknpPairCollisionFilter {
public:
    struct Key {
        unsigned int m_bodyIdA;
        unsigned int m_bodyIdB;
    };

    struct MapOperations {
        static void invalidate(Key& key) {
            key.m_bodyIdA = 0x7FFFFFFF;
            key.m_bodyIdB = 0x7FFFFFFF;
        }
    };
};

template <class KEY, class VAL, class OPS>
class hkMapBase {
public:
    enum {
        DONT_DEALLOCATE_FLAG = int(0x80000000)
    };

    struct Pair {
        KEY key;
        VAL val;
    };

    void init(void* ptr, int sizeInBytes) {
        int numSlots = int(unsigned(sizeInBytes) / sizeof(Pair));
        m_elem = static_cast<Pair*>(ptr);
        m_numElems = DONT_DEALLOCATE_FLAG;
        m_hashMod = numSlots - 1;
        for (int i = 0; i < numSlots; i++) {
            OPS::invalidate(m_elem[i].key);
        }
    }

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1418ec770
template void hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations>::init(void* ptr,
                                                                                                             int sizeInBytes);
}   // namespace ns_hkMapBase_init_hknpPairCollisionFilter

// @f4 0x1418ec7d0  Havok/common/base/container/pointermap/hkMap.h:237
namespace ns_hkMap_insert_hknpPairCollisionFilter {
// src: PC_PDB_2019 0x1418ec7d0


class hkMemoryAllocator
{
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


class hknpPairCollisionFilter
{
public:
    struct Key
    {
        hknpBodyId m_bodyIdA;
        hknpBodyId m_bodyIdB;
    };

    struct MapOperations
    {
    };
};



template class hkMap<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations,
                     hkContainerHeapAllocator>;
}   // namespace ns_hkMap_insert_hknpPairCollisionFilter

// @f4 0x1418ec8d0  Havok/common/base/container/pointermap/hkMap.cxx:371
namespace ns_hkMapBase_isOk_hknpPairCollisionFilter {

class hknpPairCollisionFilter
{
public:
	struct Key
	{
		unsigned int m_bodyIdA;
		unsigned int m_bodyIdB;
	};

	struct MapOperations
	{
		static unsigned int hash(Key key, unsigned int mod) { return (key.m_bodyIdB * 0x9e3779b1) & mod; }
		static bool equal(Key key0, Key key1) { return key0.m_bodyIdA == key1.m_bodyIdA && key0.m_bodyIdB == key1.m_bodyIdB; }
		static bool isValid(Key key) { return key.m_bodyIdA != 0x7fffffff && key.m_bodyIdB != 0x7fffffff; }
	};
};

template <typename KEY, typename VAL, typename OPS>
class hkMapBase
{
public:
	struct Pair
	{
		KEY key;
		VAL val;
	};

	hkBool isOk() const;

	Pair* m_elem;
	int m_numElems;
	int m_hashMod;
};

// src: PC_PDB_2019 0x1418ec8d0
template <typename KEY, typename VAL, typename OPS>
hkBool hkMapBase<KEY, VAL, OPS>::isOk() const
{
	// Every element must be reachable from its hash.
	for (int i = 0; i <= m_hashMod; ++i)
	{
		if (OPS::isValid(m_elem[i].key))
		{
			unsigned int j = OPS::hash(m_elem[i].key, m_hashMod);
			while (!OPS::equal(m_elem[j].key, m_elem[i].key))
			{
				j = (j + 1) & m_hashMod;
			}
		}
	}
	return true;
}

template class hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations>;
}   // namespace ns_hkMapBase_isOk_hknpPairCollisionFilter

// @f4 0x1418ec9a0  Havok/common/base/container/pointermap/hkMap.cxx:304
namespace ns_hkMapBase_remove_hknpPairCollisionFilter {
extern "C" void* hkMapBase_findKey_hknpPairCollisionFilter(void* self, void* key);
extern "C" void hkMapBase_remove_hknpPairCollisionFilter_Key_uint_MapOperations_Dummy(void* self, void* item);

struct Map
{
    char m_pad[0xc];
    unsigned int m_count;
};

// src: PC_PDB_2019 0x1418ec9a0
// hkMapBase<Key,unsigned int,MapOperations>::remove: look up a key, erase it, report success
int* hkMapBase_remove_hknpPairCollisionFilter(Map* self, int* result, void* key)
{
    void* found = hkMapBase_findKey_hknpPairCollisionFilter(self, key);
    if ((int)(unsigned __int64)found <= (int)self->m_count)
    {
        hkMapBase_remove_hknpPairCollisionFilter_Key_uint_MapOperations_Dummy(self, found);
        *result = 0;
    }
    else
    {
        *result = 1;
    }
    return result;
}
}   // namespace ns_hkMapBase_remove_hknpPairCollisionFilter

// @f4 0x1418ec9f0  Havok/common/base/container/pointermap/hkMap.cxx:236
namespace ns_hkMapBase_remove_hknpPairCollisionFilter_Key_uint_MapOperations_Dummy {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

class hknpPairCollisionFilter
{
public:
    struct Key
    {
        Key& operator=(const Key& other)
        {
            m_bodyIdA = other.m_bodyIdA;
            m_bodyIdB = other.m_bodyIdB;
            return *this;
        }

        hkUint32 m_bodyIdA;
        hkUint32 m_bodyIdB;
    };

    struct MapOperations
    {
        static hkUint32 hash(Key key, hkUint32 mod)
        {
            return (key.m_bodyIdB * 2654435761U) & mod;
        }

        static void invalidate(Key& key)
        {
            key.m_bodyIdA = 0x7fffffff;
            key.m_bodyIdB = 0x7fffffff;
        }

        static hkBool32 isValid(Key key)
        {
            return key.m_bodyIdA != 0x7fffffff && key.m_bodyIdB != 0x7fffffff;
        }

        static hkBool32 equal(const Key& key0, const Key& key1)
        {
            return key0.m_bodyIdA == key1.m_bodyIdA && key0.m_bodyIdB == key1.m_bodyIdB;
        }
    };
};


template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    // Removes the entry at it, shifting later entries of the same run back to close the gap.
    // src: PC_PDB_2019 0x1418ec9f0
    void remove(Iterator it)
    {
        hkUint32 i = static_cast<hkUint32>(reinterpret_cast<hkUlong>(it));

        --m_numElems;
        OPS::invalidate(m_elem[i].key);

        // find lowest free slot
        hkUint32 lo = (i + m_hashMod) & m_hashMod;
        while (OPS::isValid(m_elem[lo].key))
        {
            lo = (lo + m_hashMod) & m_hashMod;
        }
        lo = (lo + 1) & m_hashMod;

        // the slot which has become empty
        hkUint32 empty = i;

        // shift up, closing any gaps we find
        for (i = (i + 1) & m_hashMod; OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            hkUint32 hash = OPS::hash(m_elem[i].key, m_hashMod);
            if ((i >= lo) && (hash > empty))
            {
                continue;
            }
            else if ((i < empty) && (hash > empty || hash <= i))
            {
                continue;
            }
            else if (hash > empty && hash < lo)
            {
                continue;
            }
            m_elem[empty].key = m_elem[i].key;
            m_elem[empty].val = m_elem[i].val;
            OPS::invalidate(m_elem[i].key);
            empty = i;
        }
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template void hkMapBase<hknpPairCollisionFilter::Key, hkUint32, hknpPairCollisionFilter::MapOperations>::remove(Dummy* it);
}   // namespace ns_hkMapBase_remove_hknpPairCollisionFilter_Key_uint_MapOperations_Dummy

// @f4 0x1418ecb30  Havok/common/base/container/pointermap/hkMap.cxx:316
namespace ns_hkMapBase_reserve_hknpPairCollisionFilter {
struct hkMapBase { hkResult resizeTable(hkMemoryAllocator&, int); };

void hkMapBase_reserve_hknpPairCollisionFilter(hkMapBase* self, hkMemoryAllocator& alloc, int numElements)
{
    int need = numElements + numElements;
    int cap = 8;
    while (cap < need) cap += cap;
    self->resizeTable(alloc, cap);
}
}   // namespace ns_hkMapBase_reserve_hknpPairCollisionFilter

// @f4 0x1418ecb60  Havok/common/base/container/pointermap/hkMap.cxx:328
namespace ns_hkMapBase_resizeTable_hknpPairCollisionFilter {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;




namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

class hknpPairCollisionFilter
{
public:
    struct Key
    {
        Key& operator=(const Key& other)
        {
            m_bodyIdA = other.m_bodyIdA;
            m_bodyIdB = other.m_bodyIdB;
            return *this;
        }

        hkUint32 m_bodyIdA;
        hkUint32 m_bodyIdB;
    };

    struct MapOperations
    {
        static hkUint32 hash(Key key, hkUint32 mod)
        {
            return (key.m_bodyIdB * 2654435761U) & mod;
        }

        static void invalidate(Key& key)
        {
            key.m_bodyIdA = 0x7fffffff;
            key.m_bodyIdB = 0x7fffffff;
        }

        static hkBool32 isValid(Key key)
        {
            return key.m_bodyIdA != 0x7fffffff && key.m_bodyIdB != 0x7fffffff;
        }

        static hkBool32 equal(const Key& key0, const Key& key1)
        {
            return key0.m_bodyIdA == key1.m_bodyIdA && key0.m_bodyIdB == key1.m_bodyIdB;
        }
    };
};


template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    hkUint32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    // Rehashes into a new table of max(newcap, 8) slots.
    // src: PC_PDB_2019 0x1418ecb60
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap)
    {
        newcap = hkMath::max2(newcap, static_cast<int>(s_minimumCapacity));
        Pair* oldelem = m_elem;
        int dontDeallocate = m_numElems & static_cast<int>(DONT_DEALLOCATE_FLAG);
        int oldcap = m_hashMod + 1;
        Pair* newelem = static_cast<Pair*>(alloc.blockAlloc(static_cast<int>(sizeof(Pair)) * newcap));
        if (newelem == 0)
        {
            return HK_FAILURE;
        }
        m_elem = newelem;
        for (int i = 0; i < newcap; i++)
        {
            OPS::invalidate(m_elem[i].key);
        }
        m_numElems = 0;
        m_hashMod = newcap - 1;
        for (int i = 0; i < oldcap; i++)
        {
            if (OPS::isValid(oldelem[i].key))
            {
                insert(alloc, oldelem[i].key, oldelem[i].val);
            }
        }
        if (dontDeallocate == 0)
        {
            alloc.blockFree(oldelem, static_cast<int>(sizeof(Pair)) * oldcap);
        }
        return HK_SUCCESS;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkResult hkMapBase<hknpPairCollisionFilter::Key, hkUint32, hknpPairCollisionFilter::MapOperations>::resizeTable(hkMemoryAllocator& alloc, int newcap);
}   // namespace ns_hkMapBase_resizeTable_hknpPairCollisionFilter

// @f4 0x1418eccc0  Havok/common/base/container/pointermap/hkMap.cxx:124
#pragma push_macro("s_alloc")
namespace ns_hkMapBase_tryInsert_hknpPairCollisionFilter {
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc

namespace hknpPairCollisionFilter
{
struct Key
{
	unsigned int m_bodyIdA;
	unsigned int m_bodyIdB;
};
struct MapOperations
{
};
}

typedef hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations> MapBase;

struct hkMapBase_tryInsert_hknpPairCollisionFilter_class : MapBase
{
	unsigned int hkMapBase_tryInsert_hknpPairCollisionFilter(hkMemoryAllocator& alloc, hknpPairCollisionFilter::Key key, unsigned int val, hkResult& res);
};

// src: PC_PDB_2019 0x1418eccc0
unsigned int hkMapBase_tryInsert_hknpPairCollisionFilter_class::hkMapBase_tryInsert_hknpPairCollisionFilter(hkMemoryAllocator& alloc, hknpPairCollisionFilter::Key key, unsigned int val, hkResult& res)
{
	int n = m_numElems & 0x7fffffff;
	if (2 * n > m_hashMod)
	{
		res = resizeTable(alloc, 2 * m_hashMod + 2);
		if (res != HK_SUCCESS)
		{
			return 0;
		}
	}
	else
	{
		res = HK_SUCCESS;
	}
	return insert(alloc, key, val);
}
}   // namespace ns_hkMapBase_tryInsert_hknpPairCollisionFilter
#pragma pop_macro("s_alloc")
