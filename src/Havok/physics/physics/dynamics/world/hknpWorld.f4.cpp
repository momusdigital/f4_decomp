// Functions of Havok/physics/physics/dynamics/world/hknpWorld in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <Windows.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include "havok_base.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"
#include "shared/hkSignal2.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpStepInput.h"
#include "shared/hknpThreadSafetyCheck.h"

// @f4 0x1414ba770  Havok/physics/physics/dynamics/world/hknpWorld.cpp:392
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpWorld_ctor {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpConstraintIdDiscriminant;
struct hknpBodyId
{
    unsigned int m_value;
};
struct hknpMotionId
{
    unsigned int m_value;
};
struct hknpContactSolverType
{
    enum Enum
    {
        STREAM = 0,
        MX = 1
    };
};
class hknpBody;
class hknpMotion;
class hknpConstraint;
class hkBlockStreamAllocator;
class hknpMaterialLibrary;
class hknpMotionPropertiesLibrary;
class hknpBodyQualityLibrary;
class hknpBroadPhaseConfig;
class hknpCollisionFilter;
class hknpShapeTagCodec;
struct hknpWorldCinfo
{
    enum SimulationType
    {
        SIMULATION_TYPE_SINGLE_THREADED = 0,
        SIMULATION_TYPE_MULTI_THREADED = 1
    };
    enum LeavingBroadPhaseBehavior
    {
        ON_LEAVING_BROAD_PHASE_DO_NOTHING = 0,
        ON_LEAVING_BROAD_PHASE_REMOVE_BODY = 1,
        ON_LEAVING_BROAD_PHASE_FREEZE_BODY = 2
    };
    int m_bodyBufferCapacity;
    hknpBody *m_userBodyBuffer;
    int m_motionBufferCapacity;
    hknpMotion *m_userMotionBuffer;
    int m_constraintBufferCapacity;
    hknpConstraint *m_userConstraintBuffer;
    hkBlockStreamAllocator *m_persistentStreamAllocator;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    hkEnum<hknpWorldCinfo::SimulationType, unsigned char> m_simulationType;
    int m_numSplitterCells;
    hkVector4f m_gravity;
    hkBool m_enableContactCaching;
    hkBool m_mergeEventsBeforeDispatch;
    hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior, unsigned char> m_leavingBroadPhaseBehavior;
    hkAabb m_broadPhaseAabb;
    hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    float m_collisionTolerance;
    float m_relativeCollisionAccuracy;
    hkBool m_enableWeldingForDefaultObjects;
    hkBool m_enableWeldingForCriticalObjects;
    float m_solverTau;
    float m_solverDamp;
    int m_solverIterations;
    int m_solverMicrosteps;
    float m_defaultSolverTimestep;
    float m_maxApproachSpeedForHighQualitySolver;
    hkBool m_enableDeactivation;
    hkBool m_deleteCachesOnDeactivation;
    int m_largeIslandSize;
    hkBool m_enableSolverDynamicScheduling;
    hknpContactSolverType::Enum m_contactSolverType;
    float m_unitScale;
    hkBool m_applyUnitScaleToStaticConstants;
};
struct hknpShapeSignals
{
    enum MutationFlagsEnum
    {
        MUTATION_AABB_CHANGED = 1
    };
};
class hknpWorld;
class hknpBodyManager;
class hknpMotionManager;
class hknpConstraintManager;
class hknpBody;
class hknpMotion;
class hknpConstraint;
class hkAabb16;
class hkStringPtr;
class hknpShape;
class hknpBodyCinfo;
class hknpMotionCinfo;
class hknpConstraintCinfo;
class hknpSolverData;
class hknpStepInput;
class hknpSimulationContext;
template <class Storage> struct hkBitFieldStorage
{
    Storage m_words;
    int m_numBits;
    __forceinline hkBitFieldStorage() : m_numBits(0)
    {
    }
};
template <class Storage> class hkBitFieldBase
{
  public:
    void setSizeAndFill(int, int, int);

    Storage m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int>>>
{
};
class hknpWorld;
class __single_inheritance hknpWorldEx;

struct hknpMaterialId
{
    unsigned short m_value;
};
struct hknpBodyQualityId
{
    unsigned char m_value;
};
struct hknpEventType
{
    enum Enum
    {
        BODY_EXITED_BROAD_PHASE = 12
    };
};
typedef void (*hkWorldCallback)();
struct hknpEventSignal;
struct hknpEventHandlerInput;
struct hknpEvent;
template <class P0, class P1> class hkSignal2
{
  public:
    struct Slot;
    template <class Object, class Method> Slot *subscribe(Object *, Method, const char *);

    hkSignal2() : m_slots(0)
    {
    }

    void *m_slots;
    hkBool hkSignal2_unsubscribe_hknpWorldEx(hknpWorldEx *, void (hknpWorldEx::*)(P0, P1));
};
struct hknpEventSignal : hkSignal2<const hknpEventHandlerInput &, const hknpEvent &>
{
};
template <class P0, class P1, class P2> class hkSignal3
{
  public:
    hkSignal3() : m_slots(0)
    {
    }

    void *m_slots;
};
template <class P0> class hkSignal1
{
  public:
    struct Slot;
    template <class Object, class Method> Slot *subscribe(Object *, Method, const char *);

    hkSignal1() : m_slots(0)
    {
    }

    void *m_slots;
    template <class Object, class Method> hkBool unsubscribe(Object *, Method);
    hkBool hkSignal1_unsubscribe_hknpBodyQualityId(hknpWorldEx *, void (hknpWorldEx::*)(P0));
    void fire(P0);
};

class hkCriticalSection
{
  public:
    CRITICAL_SECTION m_section;
    ~hkCriticalSection()
    {
        DeleteCriticalSection(&m_section);
    }
};
class hknpThreadSafetyCheck
{
  public:
    hknpThreadSafetyCheck();

    class ReadAccess
    {
        hknpThreadSafetyCheck *m_check;

      public:
        explicit ReadAccess(hknpThreadSafetyCheck &check) : m_check(&check)
        {
            m_check->acquireReadAccess();
        }
        ~ReadAccess()
        {
            m_check->releaseReadAccess();
        }

      private:
        ReadAccess(const ReadAccess &);
        ReadAccess &operator=(const ReadAccess &);
    };

    struct State
    {
        unsigned int m_numReaders : 5;
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    State m_state;
    hkCriticalSection m_criticalSection;
    bool m_enabled;
    void acquireReadAccess();
    void releaseReadAccess();
};
static_assert(sizeof(hknpThreadSafetyCheck) == 56, "thread safety layout");

class hkBlockStreamAllocator : public hkReferencedObject
{
};

class hkThreadLocalBlockStreamAllocator;
class hkBlockStreamBase
{
  public:
    struct Block;
    class Stream
    {
      public:
        void initBlockStream(hkThreadLocalBlockStreamAllocator *, bool);

        hkBlockStreamAllocator *m_allocator;
        int m_numTotalElements;
        Stream *m_blockStreamPPU;
        bool m_partiallyFreed, m_zeroNewBlocks, m_isLocked, m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block *, 24> m_blocks;
        void clear(hkThreadLocalBlockStreamAllocator *);
    };
};
static_assert(sizeof(hkBlockStreamBase::Stream) == 256, "block stream layout");

class hkThreadLocalBlockStreamAllocator
{
  public:
    int m_threadId;
    hkPadSpu<hkBlockStreamAllocator *> m_allocator;
    hkPadSpu<unsigned int> m_numFreeBlocks;
    hkBlockStreamBase::Block *m_freeBlocks[8];
    hkThreadLocalBlockStreamAllocator(hkBlockStreamAllocator *bsAllocator, int threadId)
        : m_allocator(bsAllocator), m_numFreeBlocks(0)
    {
        m_threadId = threadId;
    }
    ~hkThreadLocalBlockStreamAllocator()
    {
        clear();
    }
    void clear();
};
static_assert(sizeof(hkThreadLocalBlockStreamAllocator) == 88, "thread allocator storage");

template <class T> class hkBlockStream : public hkBlockStreamBase::Stream
{
};
class hkIntSpaceUtil
{
  public:
    void set(const hkAabb &);

    // members
    hkVector4 bitOffsetLow;  // 0x00
    hkVector4 bitOffsetHigh; // 0x10
    hkVector4 bitScale;      // 0x20
    hkVector4 bitScaleInv;   // 0x30
    hkAabb aabb;             // 0x40
};
class hknpSolverInfo
{
  public:
    hknpSolverInfo();
    void setTauAndDamping(float, float);
    void setStepInfo(const hkVector4f &, float, float, int, int);

    // members
    float m_tau;                                  // 0x000
    float m_frictionTau;                          // 0x004
    hkSimdFloat32 m_damping;                      // 0x010
    hkSimdFloat32 m_deltaTime;                    // 0x020
    hkSimdFloat32 m_invDeltaTime;                 // 0x030
    hkSimdFloat32 m_subStepDeltaTime;             // 0x040
    hkSimdFloat32 m_subStepInvDeltaTime;          // 0x050
    hkSimdFloat32 m_distanceToLinearTim;          // 0x060
    hkSimdFloat32 m_linearTimToDistance;          // 0x070
    hkSimdFloat32 m_collisionTolerance;           // 0x080
    hkSimdFloat32 m_unitScale;                    // 0x090
    hkSimdFloat32 m_collisionAccuracy;            // 0x0A0
    float m_maxApproachSpeedForHighQualitySolver; // 0x0B0
    int m_numSteps;                               // 0x0B4
    float m_invNumSteps;                          // 0x0B8
    int m_numMicroSteps;                          // 0x0BC
    float m_invNumMicroSteps;                     // 0x0C0
    float m_nominalGravityLength;                 // 0x0C4
    float m_expectedDeltaTime;                    // 0x0C8
    unsigned int m_stepSolveCount;                // 0x0CC
    hkVector4 m_globalAccelerationPerSubStep;     // 0x0D0
    hkVector4 m_globalAccelerationPerStep;        // 0x0E0
    hkVector4 m_integrateVelocityFactor;          // 0x0F0
    hkVector4 m_invIntegrateVelocityFactor;       // 0x100
    hkSimdFloat32 m_rhsFactor;                    // 0x110
    hkSimdFloat32 m_frictionRhsFactor;            // 0x120
    float m_dampDivTau;                           // 0x130
    float m_tauDivDamp;                           // 0x134
    float m_dampDivFrictionTau;                   // 0x138
    float m_frictionTauDivDamp;                   // 0x13C
};
class hknpSpaceSplitter;
class hknpBodyManager
{
  public:
    hknpBodyManager(hknpWorld *, hknpBody *, unsigned int);

    ~hknpBodyManager();
    enum class ScheduledBodyFlagsEnum : unsigned short; // To-Do

    class BodyIterator
    {
      public:
        // members
        hknpBodyManager *bodyManager; // 0x00
        int bodyIndex;                // 0x08
    };

    static_assert(sizeof(BodyIterator) == 0x10, "public layout");

    class PropertyBuffer
    {
      public:
        // members
        int bufferSize;       // 0x00
        int propertySize;     // 0x04
        hkBitField occupancy; // 0x08
        void *properties;     // 0x20
    };

    static_assert(sizeof(PropertyBuffer) == 0x28, "public layout");

    class ScheduledBodyChange
    {
      public:
        // members
        hknpBodyId bodyId;                                                 // 0x00
        hkEnum<ScheduledBodyFlagsEnum, unsigned short> scheduledBodyFlags; // 0x04
        unsigned int pendingAddIndex;                                      // 0x08
    };

    static_assert(sizeof(ScheduledBodyChange) == 0x0C, "public layout");

    // members
    hknpWorld *world;                                    // 0x00
    hknpMotionManager *motionManager;                    // 0x08
    hkArray<hknpBody> bodies;                            // 0x10
    bool bodyBufferIsUserOwned;                          // 0x20
    hknpBodyId firstFreeBodyId;                          // 0x24
    hkArray<hkAabb16> previousAabbs;                     // 0x28
    hkArray<hkStringPtr> bodyNames;                      // 0x38
    hkMap<unsigned short, PropertyBuffer *> propertyMap; // 0x48
    unsigned int numAllocatedBodies;                     // 0x58
    unsigned int numMarkedBodies;                        // 0x5C
    unsigned int peakBodyIndex;                          // 0x60
    hkArray<hknpBodyId> activeBodyIds;                   // 0x68
    hkArray<unsigned char> bodyIdToCellIndexMap;         // 0x78
    hkArray<ScheduledBodyChange> scheduledBodyChanges;   // 0x88
    hkArray<unsigned int> scheduledBodyChangeIndices;    // 0x98
    hkArray<hknpBodyId> bodiesToAddAsActive;             // 0xA8
    hkArray<hknpBodyId> bodiesToAddAsInactive;           // 0xB8
};
class hknpMotionManager
{
  public:
    hknpMotionManager();
    void initialize(hknpMotion *, int, hknpBodyManager *, hknpSpaceSplitter &);

    ~hknpMotionManager();
    class CellData
    {
      public:
        // members
        hkArray<hknpMotionId> solverIdToMotionId; // 0x10
    };

    static_assert(sizeof(CellData) == 0x10, "public layout");

    // members
    hknpBodyManager *_bodyManager;       // 0x00
    hkArray<hknpMotion> _motions;        // 0x08
    bool _motionBufferIsUserOwned;       // 0x18
    hknpMotionId _firstFreeMotionId;     // 0x1C
    hknpMotionId _firstMarkedMotionId;   // 0x20
    unsigned int _numAllocatedMotions;   // 0x24
    unsigned int _numMarkedMotions;      // 0x28
    unsigned int _peakMotionIndex;       // 0x2C
    hkArray<CellData> _activeMotionGrid; // 0x30
    bool _isLocked;                      // 0x40
};
class hknpConstraintManager
{
  public:
    hknpConstraintManager(hknpWorld *, hknpConstraint *, unsigned int);

    ~hknpConstraintManager();
    // members
    hknpWorld *world;                                                                            // 0x00
    hknpConstraint *constraintBuffer;                                                            // 0x08
    unsigned int capacity;                                                                       // 0x10
    bool constraintBufferIsUserOwned;                                                            // 0x14
    hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> firstDestroyedConstraintId; // 0x18
    hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> firstFreeConstraintId;      // 0x1C
    unsigned int numAllocatedConstraints;                                                        // 0x20
    unsigned int numDestroyedConstraints;                                                        // 0x24
    hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> peakConstraintId;           // 0x28
};
class hknpCollisionCacheManager
{
  public:
    hknpCollisionCacheManager(hkThreadLocalBlockStreamAllocator *, int);
    ~hknpCollisionCacheManager();
    void clear(hkThreadLocalBlockStreamAllocator *);
    static __forceinline void *operator new(unsigned __int64 size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
    static void operator delete(void *, unsigned __int64);
    unsigned char m_cacheStorage[3136];
};
class hknpDeactivationState
{
  public:
    unsigned char m_stateStorage[16];
    void initDeactivationState(int, bool);
};
class hknpDeactivationManager
{
  public:
    hknpDeactivationManager(int);
    ~hknpDeactivationManager();
    static __forceinline void *operator new(unsigned __int64 size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
    static void operator delete(void *, unsigned __int64);
    hknpWorld *m_world;
    hkArray<hknpDeactivationState> m_deactivationStates;
    unsigned char m_managerStorage[176];
};
class hknpShapeManager
{
  public:
    hknpShapeManager();

    ~hknpShapeManager();
    class MutableShapeInfo
    {
      public:
        // members
        hknpShapeManager *m_shapeManager;                                       // 0x00
        const hknpShape *m_shape;                                               // 0x08
        hkArray<hknpBodyId> m_bodyIds;                                          // 0x10
        hkFlags<hknpShapeSignals::MutationFlagsEnum, unsigned char> m_mutations; // 0x20
    };

    static_assert(sizeof(MutableShapeInfo) == 0x28, "public layout");

    // members
    hkArray<MutableShapeInfo *> mutableShapeInfos;     // 0x00
    hkArray<MutableShapeInfo *> freeMutableShapeInfos; // 0x10
    bool isAnyShapeMutated;                            // 0x20
};
class hknpModifierManager
{
  public:
    hknpModifierManager();
    static __forceinline void *operator new(unsigned __int64 size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
    static void operator delete(void *, unsigned __int64);
    unsigned char m_modifierStorage[1560];

    ~hknpModifierManager();
};
struct hkCommand
{
    enum PrimaryType
    {
        TYPE_DEBUG_DISPLAY = 0,
        TYPE_PHYSICS_API = 1,
        TYPE_PHYSICS_INTERNAL = 2,
        TYPE_PHYSICS_EVENTS = 3
    };
};
class hkSecondaryCommandDispatcher;
class hkPrimaryCommandDispatcher
{
  public:
    hkPrimaryCommandDispatcher();
    static __forceinline void *operator new(unsigned __int64 size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
    static void operator delete(void *, unsigned __int64);
    unsigned char m_dispatcherStorage[56];
    void registerDispatcher(hkCommand::PrimaryType, hkSecondaryCommandDispatcher *);

    ~hkPrimaryCommandDispatcher();
};
class hknpCollisionQueryDispatcherBase;
class hknpCollisionDispatcher;
class hknpSimulation
{
  public:
    virtual ~hknpSimulation();
    static __forceinline void *operator new(unsigned __int64 size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
    static void operator delete(void *, unsigned __int64);
};
class hknpSpaceSplitter : public hkBaseObject
{
  public:
    virtual ~hknpSpaceSplitter();
    static __forceinline void *operator new(unsigned __int64 size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
    static void operator delete(void *, unsigned __int64);
    unsigned char m_splitterState[24];
    int m_numCells;
};
class hknpBroadPhase
{
  public:
    virtual ~hknpBroadPhase();
    static __forceinline void *operator new(unsigned __int64 size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
    static void operator delete(void *, unsigned __int64);
};
class hknpConstraintSolver : public hkReferencedObject
{
  public:
    virtual void allocateTemps();
    virtual void solveJacobians();
};
class hknpContactConstraintSolver : public hknpConstraintSolver
{
  public:
    virtual hknpContactSolverType::Enum getContactSolverType() const;
};
class hknpConstraintAtomSolver : public hknpConstraintSolver
{
  public:
    hknpConstraintAtomSolver()
    {
    }

};
class hkTask : public hkReferencedObject
{
  public:
    virtual void process();
};
class hknpPostCollideTask : public hkTask
{
  public:
    hknpPostCollideTask()
    {
    }
    hknpSimulationContext *m_context;
    hknpSolverData *m_solverData;

};
class hknpPostSolveTask : public hkTask
{
  public:
    hknpPostSolveTask()
    {
    }
    hknpSimulationContext *m_context;
    hknpSolverData *m_solverData;

};
class hknpActionManager : public hkReferencedObject
{
};
class hknpShapeTagCodec : public hkReferencedObject
{
};
class hknpNullShapeTagCodec : public hknpShapeTagCodec
{
  public:
    hknpNullShapeTagCodec();
    unsigned char m_codecStorage[8];
};

class hkSecondaryCommandDispatcher : public hkReferencedObject
{
};
class hknpApiCommandProcessor : public hkSecondaryCommandDispatcher
{
  public:
    hknpWorld *m_world;
    hknpApiCommandProcessor(hknpWorld *world) : m_world(world)
    {
    }
};
class hknpSimulationThreadContext;
class hknpInternalCommandProcessor : public hkSecondaryCommandDispatcher
{
  public:
    hknpWorld *m_world;
    hknpSolverData* m_commandData;
    hknpSimulationThreadContext* m_commandContext;
    hknpInternalCommandProcessor(hknpWorld *world) : m_world(world)
    {
        m_commandContext = 0;
        m_commandData = 0;
    }
};
class hkDebugCommandProcessor : public hkSecondaryCommandDispatcher
{
  public:
    hkDebugCommandProcessor()
    {
    }
};
class hknpMaterial;
class hknpMotionProperties;
template <class VALUE_TYPE, class FreeListIndexType, int GROWTH = 8> class hkFreeListArray
{
  public:
    hkArray<VALUE_TYPE> m_elements;
    int m_firstFree;
};
class hknpMotionPropertiesLibrary : public hkReferencedObject
{
  public:
    hknpMotionPropertiesLibrary(int);
    virtual ~hknpMotionPropertiesLibrary();
    void initialize(const hknpWorld *);
    hkSignal1<hknpMaterialId> m_entryAdded, m_entryModified, m_entryRemoved;
    hkFreeListArray<hknpMotionProperties, hknpMaterialId> m_entries;
};
class hknpMaterialLibrary : public hkReferencedObject
{
  public:
    hknpMaterialLibrary(int);
    virtual ~hknpMaterialLibrary();
    hkSignal1<hknpMaterialId> m_materialAdded, m_materialModified, m_materialRemoved;
    hkFreeListArray<hknpMaterial, hknpMaterialId> m_materials;
};
struct hknpBodyQualityLibraryCinfo
{
    float m_unitScale;
    hkBool m_enableWeldingForDefaultObjects;
    hkBool m_enableWeldingForCriticalObjects;
    hkBool m_enableContactCaching;
    hknpBodyQualityLibraryCinfo();
};
class hknpBodyQualityLibrary : public hkReferencedObject
{
  public:
    hknpBodyQualityLibrary();
    virtual ~hknpBodyQualityLibrary();
    void initialize(const hknpBodyQualityLibraryCinfo &);
    hkSignal1<hknpBodyQualityId> m_qualityModified;
    // align(16): the recorded size of the quality library needs it (the allocation-size check does not build without it)
    __declspec(align(16)) unsigned char m_qualityStorage[512];
};
class hknpEventDispatcher : public hkSecondaryCommandDispatcher
{
  public:
    hknpEventDispatcher(hknpWorld *);
    virtual ~hknpEventDispatcher();
    unsigned char m_eventStorage[72];

    hknpEventSignal &getSignal(hknpEventType::Enum);
};
class hknpEventMergeAndDispatcher : public hknpEventDispatcher
{
  public:
    hknpEventMergeAndDispatcher(hknpWorld *);
    unsigned char m_mergeStorage[16];
};
class hknpSingleCellSpaceSplitter : public hknpSpaceSplitter
{
  public:
    hknpSingleCellSpaceSplitter();
};
class hknpDynamicSpaceSplitter : public hknpSpaceSplitter
{
  public:
    hknpDynamicSpaceSplitter(int);
    unsigned char m_dynamicStorage[328];
};
class hknpBroadPhaseConfig : public hkReferencedObject
{
};
class hknpDefaultBroadPhaseConfig : public hknpBroadPhaseConfig
{
  public:
    hknpDefaultBroadPhaseConfig();
    unsigned char m_configStorage[32];
};
class hknpHybridBroadPhase : public hknpBroadPhase
{
  public:
    hknpHybridBroadPhase(int, const hknpBroadPhaseConfig *);
    unsigned char m_broadPhaseStorage[152];
};
class hknpCollisionDispatcher
{
  public:
    hknpCollisionDispatcher();
    static __forceinline void *operator new(unsigned __int64 size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
    static void operator delete(void *, unsigned __int64);
    unsigned char m_dispatchStorage[208];
};
class hknpMxContactSolver : public hknpContactConstraintSolver
{
  public:
    hknpMxContactSolver()
    {
    }
};
struct hknpStreamContactSolverTypes
{
};
class hknpStreamContactSolverBase : public hknpContactConstraintSolver, public hknpStreamContactSolverTypes
{
};
class hknpStreamContactSolver : public hknpStreamContactSolverBase
{
  public:
    hknpStreamContactSolver()
    {
    }
};
class hknpDefaultModifierSet : public hkReferencedObject
{
  public:
    hknpDefaultModifierSet();
    unsigned char m_modifierSetStorage[216];
};
class hknpCollisionFilter : public hkReferencedObject
{
  public:
    enum Type
    {
        TYPE_UNKNOWN = 0,
        TYPE_CONSTRAINT = 1
    };
    hkEnum<Type, unsigned char> m_type;
};
class hknpConstraintCollisionFilter : public hknpCollisionFilter
{
  public:
    void subscribeToWorld(hknpWorld *);
};
class hknpSingleThreadedSimulation : public hknpSimulation
{
  public:
    hknpSingleThreadedSimulation()
    {
    }
};
class hknpMultithreadedSimulation : public hknpSimulation
{
  public:
    hknpMultithreadedSimulation();
    unsigned char m_simulationStorage[408];
};
extern const hkSimdFloat32 hkcdRayCastTriangle_g_defaultTolerance;
extern hkSimdFloat32 hkcdRayCastTriangle_g_tolerance;
// setupModifierManager
void setupModifierManager(const hknpWorldCinfo *, hkReferencedObject *, hknpContactConstraintSolver *,
                   hknpConstraintAtomSolver *, hknpModifierManager *);

void notImplementedClosestPoints_hknpWorld();
void nopClosestPoints_hknpWorld();
void notImplementedShapeCast_hknpWorld();
void nopShapeCast_hknpWorld();
void hknpClosestPointFuncs_convexVsConvex_hknpWorld();
void hknpClosestPointFuncs_convexVsCompressedMesh_hknpWorld();
void hknpClosestPointFuncs_convexVsExternMesh_hknpWorld();
void hknpClosestPointFuncs_convexVsStaticCompound_hknpWorld();
void hknpClosestPointFuncs_convexVsDynamicCompound_hknpWorld();
void hknpClosestPointFuncs_convexVsHeightField_hknpWorld();
void hknpClosestPointFuncs_getClosestPointsFlipped_convexVsCompressedMesh_hknpWorld();
void hknpClosestPointFuncs_compressedMeshVsCompressedMesh_hknpWorld();
void hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_hknpWorld();
void hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_hknpWorld();
void hknpClosestPointFuncs_getClosestPointsFlipped_heightFieldVsCompressedMesh_hknpWorld();
void hknpClosestPointFuncs_getClosestPointsFlipped_convexVsExternMesh_hknpWorld();
void hknpClosestPointFuncs_externMeshVsShape_hknpWorld();
void hknpClosestPointFuncs_getClosestPointsFlipped_convexVsStaticCompound_hknpWorld();
void hknpClosestPointFuncs_compoundVsShape_hknpWorld();
void hknpClosestPointFuncs_compoundVsCompound_hknpWorld();
void hknpClosestPointFuncs_getClosestPointsFlipped_convexVsDynamicCompound_hknpWorld();
void hknpClosestPointFuncs_getClosestPointsFlipped_convexVsHeightField_hknpWorld();
void hknpClosestPointFuncs_heightFieldVsCompressedMesh_hknpWorld();
void hknpClosestPointFuncs_heightFieldVsHeightfield_hknpWorld();
void unwrapMaskedShapeClosestPointsFunc_0_hknpWorld();
void unwrapMaskedShapeClosestPointsFunc_1_hknpWorld();
void unwrapLodShapeClosestPointsFunc_0_hknpWorld();
void unwrapLodShapeClosestPointsFunc_1_hknpWorld();
void unwrapScaledConvexShapeClosestPointsFunc_0_hknpWorld();
void unwrapScaledConvexShapeClosestPointsFunc_1_hknpWorld();
void unwrapMaskedShapeClosestPointsFunc_2_hknpWorld();
void unwrapLodShapeClosestPointsFunc_2_hknpWorld();
void unwrapScaledConvexShapeClosestPointsFunc_2_hknpWorld();
void hknpCastShapeFuncs_castShapeConvex_hknpWorld();
void hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_hknpWorld();
void hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_hknpWorld();
void hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_hknpWorld();
void hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_hknpWorld();
void hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_hknpWorld();
void unwrapMaskedShapeShapeCastFunc_0_hknpWorld();
void unwrapMaskedShapeShapeCastFunc_1_hknpWorld();
void unwrapLodShapeShapeCastFunc_0_hknpWorld();
void unwrapLodShapeShapeCastFunc_1_hknpWorld();
void unwrapScaledConvexShapeShapeCastFunc_0_hknpWorld();
void unwrapScaledConvexShapeShapeCastFunc_1_hknpWorld();
void unwrapMaskedShapeShapeCastFunc_2_hknpWorld();
void unwrapLodShapeShapeCastFunc_2_hknpWorld();
void unwrapScaledConvexShapeShapeCastFunc_2_hknpWorld();

struct hknpCollisionQueryContext;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;
namespace hknpCastShapeFuncsType
{
void shapeCastFlipped(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &,
                      const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &,
                      bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
}
namespace hknpCastShapeFuncs
{
void shapeCastFlipped(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &,
                      const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &,
                      bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
}
namespace hknpCastShapeFuncsCopy
{
void shapeCastFlipped(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &,
                      const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &,
                      bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
}
namespace hknpCastShapeFuncs_1414c73f0
{
void shapeCastFlipped(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &,
                      const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &,
                      bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
}
namespace LocalHknpCastShapeFuncs
{
void shapeCastFlipped(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &,
                      const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &,
                      bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
}
typedef void (*hknpQueryDispatchFunction)();
struct hknpQueryDispatchTable
{
    hknpQueryDispatchFunction m_functions[11][11];
    void Reset(hknpQueryDispatchFunction defaultFunction, hknpQueryDispatchFunction compositeFunction,
                             unsigned int enabledTypes = ~0u)
    {
        hknpQueryDispatchFunction *compositeEntries = m_functions[0];
        hknpQueryDispatchFunction(*entries)[11] = m_functions;
        for (int row = 0; row < 11; ++row, ++entries, ++compositeEntries)
        {

            for (int column = 0; column < 11; ++column)
            {
                const unsigned int columnBit = 1u << column;
                if ((enabledTypes & columnBit) == columnBit)
                    (*entries)[column] = defaultFunction;
            }
            (*entries)[0] = compositeFunction;
            *compositeEntries = compositeFunction;
        }
    }
    void registerSpecialTypes(unsigned int enabledTypes, hknpQueryDispatchFunction collection,
                                            hknpQueryDispatchFunction collectionFlipped,
                                            hknpQueryDispatchFunction compound,
                                            hknpQueryDispatchFunction compoundFlipped, hknpQueryDispatchFunction scaled,
                                            hknpQueryDispatchFunction scaledFlipped)
    {

        for (int i = 0; i < 11; ++i)
        {
            const unsigned int typeBit = 1u << i;
            if ((enabledTypes & typeBit) == typeBit)
            {
                m_functions[8][i] = collection;
                m_functions[i][8] = collectionFlipped;
                m_functions[7][i] = compound;
                m_functions[i][7] = compoundFlipped;
                m_functions[9][i] = scaled;
                m_functions[i][9] = scaledFlipped;
            }
        }
    }
    void registerPrimitiveCast(int type, unsigned int enabledTypes,
                                             hknpQueryDispatchFunction castFunction,
                                             hknpQueryDispatchFunction flippedFunction)
    {

        for (int i = 0; i < 10; ++i)
        {
            if (i == 1)
                m_functions[type][1] = flippedFunction;
            const unsigned int typeBit = 1u << i;
            if ((enabledTypes & typeBit) == typeBit)
                m_functions[i][type] = castFunction;
        }
    }
    // Forced inline: the plain-inline form differs by a measured extent; the hknp header is not in the shipped SDK.
    __forceinline void initializeShapeCast()
    {
        Reset(notImplementedShapeCast_hknpWorld, nopShapeCast_hknpWorld);
        m_functions[1][1] = hknpCastShapeFuncs_castShapeConvex_hknpWorld;
        registerPrimitiveCast(
            6, ~0u, hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_hknpWorld,
            reinterpret_cast<hknpQueryDispatchFunction>(&hknpCastShapeFuncsType::shapeCastFlipped));
        registerPrimitiveCast(
            2, ~0u, hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_hknpWorld,
            reinterpret_cast<hknpQueryDispatchFunction>(&hknpCastShapeFuncs::shapeCastFlipped));
        registerPrimitiveCast(
            3, ~0u, hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_hknpWorld,
            reinterpret_cast<hknpQueryDispatchFunction>(&hknpCastShapeFuncsCopy::shapeCastFlipped));
        registerPrimitiveCast(
            4, ~0u, hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_hknpWorld,
            reinterpret_cast<hknpQueryDispatchFunction>(&hknpCastShapeFuncs_1414c73f0::shapeCastFlipped));
        registerPrimitiveCast(
            5, ~0u, hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_hknpWorld,
            reinterpret_cast<hknpQueryDispatchFunction>(&LocalHknpCastShapeFuncs::shapeCastFlipped));
        registerSpecialTypes(~0u, unwrapMaskedShapeShapeCastFunc_0_hknpWorld, unwrapMaskedShapeShapeCastFunc_1_hknpWorld, unwrapLodShapeShapeCastFunc_0_hknpWorld, unwrapLodShapeShapeCastFunc_1_hknpWorld, unwrapScaledConvexShapeShapeCastFunc_0_hknpWorld,
                             unwrapScaledConvexShapeShapeCastFunc_1_hknpWorld);
        m_functions[8][8] = unwrapMaskedShapeShapeCastFunc_2_hknpWorld;
        m_functions[7][7] = unwrapLodShapeShapeCastFunc_2_hknpWorld;
        m_functions[9][9] = unwrapScaledConvexShapeShapeCastFunc_2_hknpWorld;
    }
    // Forced inline: the plain-inline form differs by a measured extent; the hknp header is not in the shipped SDK.
    __forceinline void initializeClosestPoints()
    {
        Reset(notImplementedClosestPoints_hknpWorld, nopClosestPoints_hknpWorld);
        m_functions[4][2] = hknpClosestPointFuncs_compoundVsShape_hknpWorld;
        m_functions[1][1] = hknpClosestPointFuncs_convexVsConvex_hknpWorld;
        m_functions[3][3] = hknpClosestPointFuncs_externMeshVsShape_hknpWorld;
        m_functions[1][2] = hknpClosestPointFuncs_convexVsCompressedMesh_hknpWorld;
        m_functions[3][2] = hknpClosestPointFuncs_externMeshVsShape_hknpWorld;
        m_functions[2][1] = hknpClosestPointFuncs_getClosestPointsFlipped_convexVsCompressedMesh_hknpWorld;
        m_functions[3][6] = hknpClosestPointFuncs_externMeshVsShape_hknpWorld;
        m_functions[1][3] = hknpClosestPointFuncs_convexVsExternMesh_hknpWorld;
        m_functions[3][1] = hknpClosestPointFuncs_getClosestPointsFlipped_convexVsExternMesh_hknpWorld;
        m_functions[1][4] = hknpClosestPointFuncs_convexVsStaticCompound_hknpWorld;
        m_functions[2][4] = hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_hknpWorld;
        m_functions[4][1] = hknpClosestPointFuncs_getClosestPointsFlipped_convexVsStaticCompound_hknpWorld;
        m_functions[4][3] = hknpClosestPointFuncs_compoundVsShape_hknpWorld;
        m_functions[1][5] = hknpClosestPointFuncs_convexVsDynamicCompound_hknpWorld;
        m_functions[3][4] = hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_hknpWorld;
        m_functions[5][1] = hknpClosestPointFuncs_getClosestPointsFlipped_convexVsDynamicCompound_hknpWorld;
        m_functions[4][6] = hknpClosestPointFuncs_compoundVsShape_hknpWorld;
        m_functions[1][6] = hknpClosestPointFuncs_convexVsHeightField_hknpWorld;
        m_functions[6][4] = hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_hknpWorld;
        m_functions[6][1] = hknpClosestPointFuncs_getClosestPointsFlipped_convexVsHeightField_hknpWorld;
        m_functions[5][2] = hknpClosestPointFuncs_compoundVsShape_hknpWorld;
        m_functions[2][2] = hknpClosestPointFuncs_compressedMeshVsCompressedMesh_hknpWorld;
        m_functions[2][5] = hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_hknpWorld;
        m_functions[6][2] = hknpClosestPointFuncs_heightFieldVsCompressedMesh_hknpWorld;
        m_functions[5][3] = hknpClosestPointFuncs_compoundVsShape_hknpWorld;
        m_functions[2][6] = hknpClosestPointFuncs_getClosestPointsFlipped_heightFieldVsCompressedMesh_hknpWorld;
        m_functions[3][5] = hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_hknpWorld;
        m_functions[6][6] = hknpClosestPointFuncs_heightFieldVsHeightfield_hknpWorld;
        m_functions[5][6] = hknpClosestPointFuncs_compoundVsShape_hknpWorld;
        m_functions[2][3] = hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_hknpWorld;
        m_functions[6][3] = hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_hknpWorld;
        m_functions[6][5] = hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_hknpWorld;
        m_functions[4][4] = hknpClosestPointFuncs_compoundVsCompound_hknpWorld;
        m_functions[4][5] = hknpClosestPointFuncs_compoundVsCompound_hknpWorld;
        m_functions[5][4] = hknpClosestPointFuncs_compoundVsCompound_hknpWorld;
        m_functions[5][5] = hknpClosestPointFuncs_compoundVsCompound_hknpWorld;
        registerSpecialTypes(~0u, unwrapMaskedShapeClosestPointsFunc_0_hknpWorld, unwrapMaskedShapeClosestPointsFunc_1_hknpWorld, unwrapLodShapeClosestPointsFunc_0_hknpWorld, unwrapLodShapeClosestPointsFunc_1_hknpWorld, unwrapScaledConvexShapeClosestPointsFunc_0_hknpWorld,
                             unwrapScaledConvexShapeClosestPointsFunc_1_hknpWorld);
        m_functions[8][8] = unwrapMaskedShapeClosestPointsFunc_2_hknpWorld;
        m_functions[7][7] = unwrapLodShapeClosestPointsFunc_2_hknpWorld;
        m_functions[9][9] = unwrapScaledConvexShapeClosestPointsFunc_2_hknpWorld;
    }
};
class hknpCollisionQueryDispatcherBase
{
  public:
    int m_shapeTypeToDispatchType[20];
    hknpQueryDispatchTable m_closestPoints, m_shapeCast;
    static __forceinline void *operator new(unsigned __int64 size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
    static void operator delete(void *, unsigned __int64);
    // Forced inline: the plain-inline form differs by a measured extent; the hknp header is not in the shipped SDK.
    __forceinline hknpCollisionQueryDispatcherBase()
    {
        for (int i = 0; i < 20; i++)
        {
            int type;
            switch (i)
            {
            case 15:
                type = 0;
                break;
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                type = 1;
                break;
            case 5:
                type = 2;
                break;
            case 6:
                type = 3;
                break;
            case 7:
                type = 4;
                break;
            case 8:
                type = 5;
                break;
            case 9:
            case 10:
                type = 6;
                break;
            case 16:
            case 17:
            case 18:
            case 19:
                type = 10;
                break;
            case 14:
                type = 7;
                break;
            case 12:
            case 13:
                type = 8;
                break;
            case 11:
                type = 9;
                break;
            default:
                type = 11;
                break;
            }
            m_shapeTypeToDispatchType[i] = type;
        }

        m_closestPoints.initializeClosestPoints();
        m_shapeCast.initializeShapeCast();
    }
};

class hknpWorldSignals
{
  public:
    ~hknpWorldSignals();
    class WorldDestroyedSignal : public hkSignal1<hknpWorld *>
    {
      public:
    };

    static_assert(sizeof(WorldDestroyedSignal) == 0x08, "public layout");

    class WorldShiftedSignal : public hkSignal2<hknpWorld *, const hkVector4 &>
    {
      public:
    };

    static_assert(sizeof(WorldShiftedSignal) == 0x08, "public layout");

    class BodyBufferFullSignal : public hkSignal2<hknpWorld *, hknpBodyManager *>
    {
      public:
    };

    static_assert(sizeof(BodyBufferFullSignal) == 0x08, "public layout");

    class BodyBufferChangedSignal : public hkSignal2<hknpWorld *, hknpBodyManager *>
    {
      public:
    };

    static_assert(sizeof(BodyBufferChangedSignal) == 0x08, "public layout");

    class BodyCreatedSignal : public hkSignal3<hknpWorld *, const hknpBodyCinfo *, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(BodyCreatedSignal) == 0x08, "public layout");

    class BodyAddedSignal : public hkSignal2<hknpWorld *, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(BodyAddedSignal) == 0x08, "public layout");

    class BodyRemovedSignal : public hkSignal2<hknpWorld *, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(BodyRemovedSignal) == 0x08, "public layout");

    class BodyDestroyedSignal : public hkSignal2<hknpWorld *, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(BodyDestroyedSignal) == 0x08, "public layout");

    class MotionBufferFullSignal : public hkSignal2<hknpWorld *, hknpMotionManager *>
    {
      public:
    };

    static_assert(sizeof(MotionBufferFullSignal) == 0x08, "public layout");

    class MotionBufferChangedSignal : public hkSignal2<hknpWorld *, hknpMotionManager *>
    {
      public:
    };

    static_assert(sizeof(MotionBufferChangedSignal) == 0x08, "public layout");

    class MotionCreatedSignal : public hkSignal3<hknpWorld *, const hknpMotionCinfo *, hknpMotionId>
    {
      public:
    };

    static_assert(sizeof(MotionCreatedSignal) == 0x08, "public layout");

    class MotionDestroyedSignal : public hkSignal2<hknpWorld *, hknpMotionId>
    {
      public:
    };

    static_assert(sizeof(MotionDestroyedSignal) == 0x08, "public layout");

    class StaticBodyMovedSignal : public hkSignal2<hknpWorld *, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(StaticBodyMovedSignal) == 0x08, "public layout");

    class BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *, hknpBodyId, bool>
    {
      public:
    };

    static_assert(sizeof(BodySwitchStaticDynamicSignal) == 0x08, "public layout");

    class BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *, hknpBodyId, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(BodyAttachToCompoundSignal) == 0x08, "public layout");

    class BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *, hknpBodyId, hknpMotionId>
    {
      public:
    };

    static_assert(sizeof(BodyDetachToCompoundSignal) == 0x08, "public layout");

    class BodyShapeSetSignal : public hkSignal3<hknpWorld *, hknpBodyId, hkRefPtr<const hknpShape> &>
    {
      public:
    };

    static_assert(sizeof(BodyShapeSetSignal) == 0x08, "public layout");

    class BodyChangedSignal : public hkSignal2<hknpWorld *, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(BodyChangedSignal) == 0x08, "public layout");

    class ConstraintBufferFullSignal : public hkSignal2<hknpWorld *, hknpConstraintManager *>
    {
      public:
    };

    static_assert(sizeof(ConstraintBufferFullSignal) == 0x08, "public layout");

    class ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *, hknpConstraintManager *>
    {
      public:
    };

    static_assert(sizeof(ConstraintBufferChangedSignal) == 0x08, "public layout");

    class ConstraintCreatedSignal : public hkSignal3<hknpWorld *, const hknpConstraintCinfo *,
                                                     hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant>>
    {
      public:
    };

    static_assert(sizeof(ConstraintCreatedSignal) == 0x08, "public layout");

    class ConstraintDestroyedSignal
        : public hkSignal2<hknpWorld *, hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant>>
    {
      public:
    };

    static_assert(sizeof(ConstraintDestroyedSignal) == 0x08, "public layout");

    class ConstraintEnabledSignal
        : public hkSignal2<hknpWorld *, hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant>>
    {
      public:
    };

    static_assert(sizeof(ConstraintEnabledSignal) == 0x08, "public layout");

    class ConstraintDisabledSignal
        : public hkSignal2<hknpWorld *, hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant>>
    {
      public:
    };

    static_assert(sizeof(ConstraintDisabledSignal) == 0x08, "public layout");

    class ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *, hknpConstraint *>
    {
      public:
    };

    static_assert(sizeof(ImmediateConstraintAddedSignal) == 0x08, "public layout");

    class PreCollideSignal : public hkSignal2<hknpWorld *, const hknpStepInput &>
    {
      public:
    };

    static_assert(sizeof(PreCollideSignal) == 0x08, "public layout");

    class PostCollideSignal : public hkSignal2<hknpWorld *, hknpSolverData *>
    {
      public:
    };

    static_assert(sizeof(PostCollideSignal) == 0x08, "public layout");

    class PreSolveSignal : public hkSignal2<hknpWorld *, hknpSolverData *>
    {
      public:
    };

    static_assert(sizeof(PreSolveSignal) == 0x08, "public layout");

    class PostSolveSignal : public hkSignal1<hknpWorld *>
    {
      public:
    };

    static_assert(sizeof(PostSolveSignal) == 0x08, "public layout");

    // members
    WorldDestroyedSignal worldDestroyed;                     // 0x00
    WorldShiftedSignal worldShifted;                         // 0x08
    BodyBufferFullSignal bodyBufferFull;                     // 0x10
    BodyBufferChangedSignal bodyBufferChanged;               // 0x18
    BodyCreatedSignal bodyCreated;                           // 0x20
    BodyAddedSignal bodyAdded;                               // 0x28
    BodyRemovedSignal bodyRemoved;                           // 0x30
    BodyDestroyedSignal bodyDestroyed;                       // 0x38
    MotionBufferFullSignal motionBufferFull;                 // 0x40
    MotionBufferChangedSignal motionBufferChanged;           // 0x48
    MotionCreatedSignal motionCreated;                       // 0x50
    MotionDestroyedSignal motionDestroyed;                   // 0x58
    StaticBodyMovedSignal staticBodyMoved;                   // 0x60
    BodySwitchStaticDynamicSignal bodySwitchStaticDynamic;   // 0x68
    BodyAttachToCompoundSignal bodyAttached;                 // 0x70
    BodyDetachToCompoundSignal bodyDetached;                 // 0x78
    BodyShapeSetSignal bodyShapeChanged;                     // 0x80
    BodyChangedSignal bodyChanged;                           // 0x88
    ConstraintBufferFullSignal constraintBufferFull;         // 0x90
    ConstraintBufferChangedSignal constraintBufferChanged;   // 0x98
    ConstraintCreatedSignal constraintCreated;               // 0xA0
    ConstraintDestroyedSignal constraintDestroyed;           // 0xA8
    ConstraintEnabledSignal constraintEnabled;               // 0xB0
    ConstraintDisabledSignal constraintDisabled;             // 0xB8
    ImmediateConstraintAddedSignal immediateConstraintAdded; // 0xC0
    PreCollideSignal preCollide;                             // 0xC8
    PostCollideSignal postCollide;                           // 0xD0
    PreSolveSignal preSolve;                                 // 0xD8
    PostSolveSignal postSolve;                               // 0xE0
};

struct hknpSolverVelocity
{
    float m_linearVelocity[4];
    float m_angularVelocity[4];
};
struct hknpSolverSumVelocity
{
    float m_linearVelocity[4];
    float m_angularVelocity[4];
};
static_assert(sizeof(hknpSolverVelocity) == 32, "solver velocity storage");

class hknpWorld : public hkReferencedObject
{
  public:
    hknpWorld(const hknpWorldCinfo &);
    void setShapeTagCodec(hknpShapeTagCodec *);
    hknpEventSignal &getEventSignal(hknpEventType::Enum);

    enum SimulationStage
    {
        SIMULATION_DONE = 1
    };
    virtual ~hknpWorld();
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    hknpModifierManager *m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator *m_stepLocalStreamAllocator;
    hknpSimulation *m_simulation;
    hknpSpaceSplitter *m_spaceSplitter;
    hknpBroadPhase *m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager *m_collisionCacheManager;
    hknpCollisionDispatcher *m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase *m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    hkBlockStream<char> m_lastFrameContactData;
    hknpContactSolverType::Enum m_contactSolverType;
    hknpContactConstraintSolver *m_contactSolver;
    hknpConstraintAtomSolver *m_constraintAtomSolver;
    hknpSolverInfo m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager *m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    hknpWorldSignals m_signals;
    hkPrimaryCommandDispatcher *m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    unsigned __int64 m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    hkBitField m_dirtyMaterials;
    hkBitField m_dirtyQualities;
    hknpShapeManager m_shapeManager;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec *m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    hknpPostCollideTask *m_postCollideTask;
    hknpPostSolveTask *m_postSolveTask;
    hkEnum<SimulationStage, unsigned int> m_simulationStage;
    hknpSimulationContext *m_simulationContext;
    hknpActionManager *m_actionManager;
    hkEnum<hknpWorldCinfo::SimulationType, unsigned char> m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior, unsigned char> m_leavingBroadPhaseBehavior;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    hknpEventDispatcher *getEventDispatcher() const
    {
        hknpThreadSafetyCheck::ReadAccess access(m_threadSafetyCheck);
        return m_eventDispatcher.val();
    }
};
class __single_inheritance hknpWorldEx : public hknpWorld
{
  public:
    // freezeBodiesWhichLeftTheBroadPhase
    void freezeBodiesWhichLeftTheBroadPhase(const hknpEventHandlerInput &, const hknpEvent &);
    // removeBodiesWhichLeftTheBroadPhase
    void removeBodiesWhichLeftTheBroadPhase(const hknpEventHandlerInput &, const hknpEvent &);
    void onMaterialModifiedSignal(hknpMaterialId);
    void onMaterialAddedSignal(hknpMaterialId);
    void onQualityModifiedSignal(hknpBodyQualityId);
};

// src: PC_PDB_2019 0x1414ba770
hknpWorld::hknpWorld(const hknpWorldCinfo &cinfo)
    : m_bodyManager(0, cinfo.m_userBodyBuffer, cinfo.m_bodyBufferCapacity),
      m_constraintManager(0, cinfo.m_userConstraintBuffer, cinfo.m_constraintBufferCapacity), m_contactSolver(0),
      m_userData(0), m_actionManager(0)
{
    m_bodyManager.world = this;
    m_constraintManager.world = this;
    m_simulationStage = SIMULATION_DONE;
    m_gravity = cinfo.m_gravity;
    m_collisionTolerance.setFromFloat(cinfo.m_collisionTolerance);
    if (cinfo.m_applyUnitScaleToStaticConstants)
    {
        hkSimdFloat32 unitScale;
        unitScale.setFromFloat(cinfo.m_unitScale);
        hkcdRayCastTriangle_g_tolerance.m_real = _mm_mul_ps(unitScale.m_real, hkcdRayCastTriangle_g_defaultTolerance.m_real);
    }
    m_persistentStreamAllocator = cinfo.m_persistentStreamAllocator;
    m_solverInfo.m_unitScale.setFromFloat(cinfo.m_unitScale);
    m_solverInfo.m_collisionAccuracy.setFromFloat(cinfo.m_relativeCollisionAccuracy * cinfo.m_unitScale);
    m_solverInfo.setTauAndDamping(cinfo.m_solverTau, cinfo.m_solverDamp);
    m_solverInfo.setStepInfo(m_gravity, cinfo.m_collisionTolerance, cinfo.m_defaultSolverTimestep,
                             cinfo.m_solverIterations, cinfo.m_solverMicrosteps);
    m_solverInfo.m_maxApproachSpeedForHighQualitySolver = cinfo.m_maxApproachSpeedForHighQualitySolver;

    if (cinfo.m_materialLibrary.val() == 0)
        m_materialLibrary.setAndDontIncrementRefCount(new hknpMaterialLibrary(16));
    else
        m_materialLibrary = cinfo.m_materialLibrary;
    m_materialLibrary->m_materialAdded.subscribe(this,
                                                 &hknpWorldEx::onMaterialAddedSignal, "hknpWorldEx");
    m_materialLibrary->m_materialModified.subscribe(this,
                                                    &hknpWorldEx::onMaterialModifiedSignal, "hknpWorldEx");
    m_dirtyMaterials.setSizeAndFill(0, m_materialLibrary->m_materials.m_elements.getSize(), 0);

    if (cinfo.m_motionPropertiesLibrary.val() == 0)
    {
        hknpMotionPropertiesLibrary *library = new hknpMotionPropertiesLibrary(16);
        m_motionPropertiesLibrary.setAndDontIncrementRefCount(library);
        library->initialize(this);
    }
    else
        m_motionPropertiesLibrary = cinfo.m_motionPropertiesLibrary;

    if (cinfo.m_qualityLibrary.val() == 0)
    {
        m_qualityLibrary.setAndDontIncrementRefCount(new hknpBodyQualityLibrary());
        hknpBodyQualityLibraryCinfo bqtCinfo;
        bqtCinfo.m_unitScale = cinfo.m_unitScale;
        bqtCinfo.m_enableWeldingForDefaultObjects = cinfo.m_enableWeldingForDefaultObjects;
        bqtCinfo.m_enableWeldingForCriticalObjects = cinfo.m_enableWeldingForCriticalObjects;
        hkBool enableContactCaching = cinfo.m_enableContactCaching;
        if (cinfo.m_contactSolverType != hknpContactSolverType::STREAM)
            enableContactCaching = false;
        bqtCinfo.m_enableContactCaching = enableContactCaching;
        m_qualityLibrary->initialize(bqtCinfo);
    }
    else
        m_qualityLibrary = cinfo.m_qualityLibrary;
    m_qualityLibrary->m_qualityModified.subscribe(this,
                                                  &hknpWorldEx::onQualityModifiedSignal, "hknpWorldEx");
    m_dirtyQualities.setSizeAndFill(0, 32, 0);

    m_commandDispatcher = new hkPrimaryCommandDispatcher();
    m_mergeEventsBeforeDispatch = cinfo.m_mergeEventsBeforeDispatch;
    if (cinfo.m_mergeEventsBeforeDispatch)
        m_eventDispatcher = new hknpEventMergeAndDispatcher(this);
    else
        m_eventDispatcher = new hknpEventDispatcher(this);
    hknpApiCommandProcessor *api = new hknpApiCommandProcessor(this);
    hknpInternalCommandProcessor *internal = new hknpInternalCommandProcessor(this);
    hkDebugCommandProcessor *debug = new hkDebugCommandProcessor();
    m_internalPhysicsCommandDispatcher = internal;
    m_commandDispatcher->registerDispatcher(hkCommand::TYPE_DEBUG_DISPLAY, debug);
    m_commandDispatcher->registerDispatcher(hkCommand::TYPE_PHYSICS_API, api);
    m_commandDispatcher->registerDispatcher(hkCommand::TYPE_PHYSICS_EVENTS, m_eventDispatcher.val());
    m_commandDispatcher->registerDispatcher(hkCommand::TYPE_PHYSICS_INTERNAL, internal);
    api->removeReference();
    internal->removeReference();
    debug->removeReference();
    m_eventDispatcher->removeReference();

    m_simulationType = cinfo.m_simulationType;
    if (cinfo.m_simulationType == hknpWorldCinfo::SIMULATION_TYPE_SINGLE_THREADED)
        m_spaceSplitter = new hknpSingleCellSpaceSplitter();
    else
        m_spaceSplitter = new hknpDynamicSpaceSplitter(cinfo.m_numSplitterCells);
    m_contactCachingEnabled = cinfo.m_enableContactCaching;
    m_intSpaceUtil.set(cinfo.m_broadPhaseAabb);
    if (cinfo.m_broadPhaseConfig.val())
        m_broadPhase = new hknpHybridBroadPhase(cinfo.m_bodyBufferCapacity, cinfo.m_broadPhaseConfig.val());
    else
    {
        hknpDefaultBroadPhaseConfig *config = new hknpDefaultBroadPhaseConfig();
        m_broadPhase = new hknpHybridBroadPhase(cinfo.m_bodyBufferCapacity, config);
        config->removeReference();
    }
    m_nullShapeTagCodec = new hknpNullShapeTagCodec();
    m_collisionDispatcher = new hknpCollisionDispatcher();
    m_deactivationManager = new hknpDeactivationManager(cinfo.m_largeIslandSize);
    m_deactivationManager->m_world = this;
    m_deactivationEnabled = cinfo.m_enableDeactivation;
    m_deleteCachesOnDeactivation = cinfo.m_deleteCachesOnDeactivation;
    m_motionManager.initialize(cinfo.m_userMotionBuffer, cinfo.m_motionBufferCapacity, &m_bodyManager,
                               *m_spaceSplitter);
    m_bodyManager.motionManager = &m_motionManager;
    int extra = 0;
    if (cinfo.m_simulationType != hknpWorldCinfo::SIMULATION_TYPE_SINGLE_THREADED)
        extra = 0x210;
    m_solverVelocities.reserve(cinfo.m_motionBufferCapacity + extra);
    m_solverSumVelocities.reserve(cinfo.m_motionBufferCapacity + extra);
    if (cinfo.m_motionBufferCapacity > m_deactivationManager->m_deactivationStates.getSize())
        m_deactivationManager->m_deactivationStates.setSize(cinfo.m_motionBufferCapacity);
    m_deactivationManager->m_deactivationStates[0].initDeactivationState(0, true);
    m_constraintAtomSolver = new hknpConstraintAtomSolver();
    if (cinfo.m_contactSolverType == hknpContactSolverType::MX)
        m_contactSolver = new hknpMxContactSolver();
    else
        m_contactSolver = new hknpStreamContactSolver();
    m_contactSolverType = m_contactSolver->getContactSolverType();
    {
        hkThreadLocalBlockStreamAllocator alloc(m_persistentStreamAllocator.val(), -1);
        m_collisionCacheManager = new hknpCollisionCacheManager(&alloc, m_spaceSplitter->m_numCells);
        alloc.clear();
        m_lastFrameContactData.initBlockStream(&alloc, false);
    }
    m_modifierManager = new hknpModifierManager();
    m_defaultModifierSet = new hknpDefaultModifierSet();
    setupModifierManager(&cinfo, m_defaultModifierSet.val(), m_contactSolver, m_constraintAtomSolver, m_modifierManager);
    setShapeTagCodec(cinfo.m_shapeTagCodec.val());
    m_leavingBroadPhaseBehavior = cinfo.m_leavingBroadPhaseBehavior;
    if (cinfo.m_leavingBroadPhaseBehavior == hknpWorldCinfo::ON_LEAVING_BROAD_PHASE_FREEZE_BODY)
        getEventSignal(hknpEventType::BODY_EXITED_BROAD_PHASE)
            .subscribe(this, &hknpWorldEx::freezeBodiesWhichLeftTheBroadPhase,
                       "hknpWorld::freezeBodiesWhichLeftTheBroadPhase");
    else if (cinfo.m_leavingBroadPhaseBehavior == hknpWorldCinfo::ON_LEAVING_BROAD_PHASE_REMOVE_BODY)
        getEventSignal(hknpEventType::BODY_EXITED_BROAD_PHASE)
            .subscribe(this, &hknpWorldEx::removeBodiesWhichLeftTheBroadPhase,
                       "hknpWorld::removeBodiesWhichLeftTheBroadPhase");
    m_enableSolverDynamicScheduling = cinfo.m_enableSolverDynamicScheduling;
    if (cinfo.m_simulationType == hknpWorldCinfo::SIMULATION_TYPE_SINGLE_THREADED)
        m_simulation = new hknpSingleThreadedSimulation();
    else
        m_simulation = new hknpMultithreadedSimulation();
    m_postCollideTask = new hknpPostCollideTask();
    m_postSolveTask = new hknpPostSolveTask();
    m_collisionQueryDispatcher = new hknpCollisionQueryDispatcherBase();
    if (cinfo.m_collisionFilter.val() && cinfo.m_collisionFilter->m_type == hknpCollisionFilter::TYPE_CONSTRAINT)
        static_cast<hknpConstraintCollisionFilter *>(cinfo.m_collisionFilter.val())->subscribeToWorld(this);
    m_consistencyChecksEnabled = false;
}

static_assert(sizeof(hknpWorld) == 1744, "world layout");
static_assert(offsetof(hknpWorld, m_bodyManager) == 16, "world field m_bodyManager");
static_assert(offsetof(hknpWorld, m_motionManager) == 216, "world field m_motionManager");
static_assert(offsetof(hknpWorld, m_constraintManager) == 288, "world field m_constraintManager");
static_assert(offsetof(hknpWorld, m_modifierManager) == 336, "world field m_modifierManager");
static_assert(offsetof(hknpWorld, m_persistentStreamAllocator) == 344, "world field m_persistentStreamAllocator");
static_assert(offsetof(hknpWorld, m_stepLocalStreamAllocator) == 352, "world field m_stepLocalStreamAllocator");
static_assert(offsetof(hknpWorld, m_simulation) == 360, "world field m_simulation");
static_assert(offsetof(hknpWorld, m_spaceSplitter) == 368, "world field m_spaceSplitter");
static_assert(offsetof(hknpWorld, m_broadPhase) == 376, "world field m_broadPhase");
static_assert(offsetof(hknpWorld, m_intSpaceUtil) == 384, "world field m_intSpaceUtil");
static_assert(offsetof(hknpWorld, m_collisionTolerance) == 480, "world field m_collisionTolerance");
static_assert(offsetof(hknpWorld, m_collisionCacheManager) == 496, "world field m_collisionCacheManager");
static_assert(offsetof(hknpWorld, m_collisionDispatcher) == 504, "world field m_collisionDispatcher");
static_assert(offsetof(hknpWorld, m_collisionQueryDispatcher) == 512, "world field m_collisionQueryDispatcher");
static_assert(offsetof(hknpWorld, m_contactCachingEnabled) == 520, "world field m_contactCachingEnabled");
static_assert(offsetof(hknpWorld, m_lastFrameContactData) == 528, "world field m_lastFrameContactData");
static_assert(offsetof(hknpWorld, m_contactSolverType) == 784, "world field m_contactSolverType");
static_assert(offsetof(hknpWorld, m_contactSolver) == 792, "world field m_contactSolver");
static_assert(offsetof(hknpWorld, m_constraintAtomSolver) == 800, "world field m_constraintAtomSolver");
static_assert(offsetof(hknpWorld, m_solverInfo) == 816, "world field m_solverInfo");
static_assert(offsetof(hknpWorld, m_enableSolverDynamicScheduling) == 1136,
              "world field m_enableSolverDynamicScheduling");
static_assert(offsetof(hknpWorld, m_solverVelocities) == 1144, "world field m_solverVelocities");
static_assert(offsetof(hknpWorld, m_solverSumVelocities) == 1160, "world field m_solverSumVelocities");
static_assert(offsetof(hknpWorld, m_deactivationEnabled) == 1176, "world field m_deactivationEnabled");
static_assert(offsetof(hknpWorld, m_deactivationManager) == 1184, "world field m_deactivationManager");
static_assert(offsetof(hknpWorld, m_deleteCachesOnDeactivation) == 1192, "world field m_deleteCachesOnDeactivation");
static_assert(offsetof(hknpWorld, m_signals) == 1200, "world field m_signals");
static_assert(offsetof(hknpWorld, m_commandDispatcher) == 1432, "world field m_commandDispatcher");
static_assert(offsetof(hknpWorld, m_traceDispatcher) == 1440, "world field m_traceDispatcher");
static_assert(offsetof(hknpWorld, m_userData) == 1448, "world field m_userData");
static_assert(offsetof(hknpWorld, m_gravity) == 1456, "world field m_gravity");
static_assert(offsetof(hknpWorld, m_defaultModifierSet) == 1472, "world field m_defaultModifierSet");
static_assert(offsetof(hknpWorld, m_materialLibrary) == 1480, "world field m_materialLibrary");
static_assert(offsetof(hknpWorld, m_motionPropertiesLibrary) == 1488, "world field m_motionPropertiesLibrary");
static_assert(offsetof(hknpWorld, m_qualityLibrary) == 1496, "world field m_qualityLibrary");
static_assert(offsetof(hknpWorld, m_dirtyMaterials) == 1504, "world field m_dirtyMaterials");
static_assert(offsetof(hknpWorld, m_dirtyQualities) == 1528, "world field m_dirtyQualities");
static_assert(offsetof(hknpWorld, m_shapeManager) == 1552, "world field m_shapeManager");
static_assert(offsetof(hknpWorld, m_shapeTagCodec) == 1592, "world field m_shapeTagCodec");
static_assert(offsetof(hknpWorld, m_nullShapeTagCodec) == 1600, "world field m_nullShapeTagCodec");
static_assert(offsetof(hknpWorld, m_eventDispatcher) == 1608, "world field m_eventDispatcher");
static_assert(offsetof(hknpWorld, m_internalPhysicsCommandDispatcher) == 1616,
              "world field m_internalPhysicsCommandDispatcher");
static_assert(offsetof(hknpWorld, m_consistencyChecksEnabled) == 1624, "world field m_consistencyChecksEnabled");
static_assert(offsetof(hknpWorld, m_postCollideTask) == 1632, "world field m_postCollideTask");
static_assert(offsetof(hknpWorld, m_postSolveTask) == 1640, "world field m_postSolveTask");
static_assert(offsetof(hknpWorld, m_simulationStage) == 1648, "world field m_simulationStage");
static_assert(offsetof(hknpWorld, m_simulationContext) == 1656, "world field m_simulationContext");
static_assert(offsetof(hknpWorld, m_actionManager) == 1664, "world field m_actionManager");
static_assert(offsetof(hknpWorld, m_simulationType) == 1672, "world field m_simulationType");
static_assert(offsetof(hknpWorld, m_mergeEventsBeforeDispatch) == 1673, "world field m_mergeEventsBeforeDispatch");
static_assert(offsetof(hknpWorld, m_leavingBroadPhaseBehavior) == 1674, "world field m_leavingBroadPhaseBehavior");
static_assert(offsetof(hknpWorld, m_threadSafetyCheck) == 1680, "world field m_threadSafetyCheck");

static_assert(sizeof(hknpWorldCinfo) == 256, "construction info layout");
static_assert(offsetof(hknpWorldCinfo, m_bodyBufferCapacity) == 0, "construction field m_bodyBufferCapacity");
static_assert(offsetof(hknpWorldCinfo, m_userBodyBuffer) == 8, "construction field m_userBodyBuffer");
static_assert(offsetof(hknpWorldCinfo, m_motionBufferCapacity) == 16, "construction field m_motionBufferCapacity");
static_assert(offsetof(hknpWorldCinfo, m_userMotionBuffer) == 24, "construction field m_userMotionBuffer");
static_assert(offsetof(hknpWorldCinfo, m_constraintBufferCapacity) == 32,
              "construction field m_constraintBufferCapacity");
static_assert(offsetof(hknpWorldCinfo, m_userConstraintBuffer) == 40, "construction field m_userConstraintBuffer");
static_assert(offsetof(hknpWorldCinfo, m_persistentStreamAllocator) == 48,
              "construction field m_persistentStreamAllocator");
static_assert(offsetof(hknpWorldCinfo, m_materialLibrary) == 56, "construction field m_materialLibrary");
static_assert(offsetof(hknpWorldCinfo, m_motionPropertiesLibrary) == 64,
              "construction field m_motionPropertiesLibrary");
static_assert(offsetof(hknpWorldCinfo, m_qualityLibrary) == 72, "construction field m_qualityLibrary");
static_assert(offsetof(hknpWorldCinfo, m_simulationType) == 80, "construction field m_simulationType");
static_assert(offsetof(hknpWorldCinfo, m_numSplitterCells) == 84, "construction field m_numSplitterCells");
static_assert(offsetof(hknpWorldCinfo, m_gravity) == 96, "construction field m_gravity");
static_assert(offsetof(hknpWorldCinfo, m_enableContactCaching) == 112, "construction field m_enableContactCaching");
static_assert(offsetof(hknpWorldCinfo, m_mergeEventsBeforeDispatch) == 113,
              "construction field m_mergeEventsBeforeDispatch");
static_assert(offsetof(hknpWorldCinfo, m_leavingBroadPhaseBehavior) == 114,
              "construction field m_leavingBroadPhaseBehavior");
static_assert(offsetof(hknpWorldCinfo, m_broadPhaseAabb) == 128, "construction field m_broadPhaseAabb");
static_assert(offsetof(hknpWorldCinfo, m_broadPhaseConfig) == 160, "construction field m_broadPhaseConfig");
static_assert(offsetof(hknpWorldCinfo, m_collisionFilter) == 168, "construction field m_collisionFilter");
static_assert(offsetof(hknpWorldCinfo, m_shapeTagCodec) == 176, "construction field m_shapeTagCodec");
static_assert(offsetof(hknpWorldCinfo, m_collisionTolerance) == 184, "construction field m_collisionTolerance");
static_assert(offsetof(hknpWorldCinfo, m_relativeCollisionAccuracy) == 188,
              "construction field m_relativeCollisionAccuracy");
static_assert(offsetof(hknpWorldCinfo, m_enableWeldingForDefaultObjects) == 192,
              "construction field m_enableWeldingForDefaultObjects");
static_assert(offsetof(hknpWorldCinfo, m_enableWeldingForCriticalObjects) == 193,
              "construction field m_enableWeldingForCriticalObjects");
static_assert(offsetof(hknpWorldCinfo, m_solverTau) == 196, "construction field m_solverTau");
static_assert(offsetof(hknpWorldCinfo, m_solverDamp) == 200, "construction field m_solverDamp");
static_assert(offsetof(hknpWorldCinfo, m_solverIterations) == 204, "construction field m_solverIterations");
static_assert(offsetof(hknpWorldCinfo, m_solverMicrosteps) == 208, "construction field m_solverMicrosteps");
static_assert(offsetof(hknpWorldCinfo, m_defaultSolverTimestep) == 212, "construction field m_defaultSolverTimestep");
static_assert(offsetof(hknpWorldCinfo, m_maxApproachSpeedForHighQualitySolver) == 216,
              "construction field m_maxApproachSpeedForHighQualitySolver");
static_assert(offsetof(hknpWorldCinfo, m_enableDeactivation) == 220, "construction field m_enableDeactivation");
static_assert(offsetof(hknpWorldCinfo, m_deleteCachesOnDeactivation) == 221,
              "construction field m_deleteCachesOnDeactivation");
static_assert(offsetof(hknpWorldCinfo, m_largeIslandSize) == 224, "construction field m_largeIslandSize");
static_assert(offsetof(hknpWorldCinfo, m_enableSolverDynamicScheduling) == 228,
              "construction field m_enableSolverDynamicScheduling");
static_assert(offsetof(hknpWorldCinfo, m_contactSolverType) == 232, "construction field m_contactSolverType");
static_assert(offsetof(hknpWorldCinfo, m_unitScale) == 236, "construction field m_unitScale");
static_assert(offsetof(hknpWorldCinfo, m_applyUnitScaleToStaticConstants) == 240,
              "construction field m_applyUnitScaleToStaticConstants");
static_assert(sizeof(hknpMaterialLibrary) == 64, "hknpMaterialLibrary allocation size");
static_assert(sizeof(hknpMotionPropertiesLibrary) == 64, "hknpMotionPropertiesLibrary allocation size");
static_assert(sizeof(hknpBodyQualityLibrary) == 544, "hknpBodyQualityLibrary allocation size");
static_assert(sizeof(hknpEventDispatcher) == 88, "hknpEventDispatcher allocation size");
static_assert(sizeof(hknpEventMergeAndDispatcher) == 104, "hknpEventMergeAndDispatcher allocation size");
static_assert(sizeof(hknpApiCommandProcessor) == 24, "hknpApiCommandProcessor allocation size");
static_assert(sizeof(hknpInternalCommandProcessor) == 40, "hknpInternalCommandProcessor allocation size");
static_assert(sizeof(hkDebugCommandProcessor) == 16, "hkDebugCommandProcessor allocation size");
static_assert(sizeof(hknpSingleCellSpaceSplitter) == 40, "hknpSingleCellSpaceSplitter allocation size");
static_assert(sizeof(hknpDynamicSpaceSplitter) == 368, "hknpDynamicSpaceSplitter allocation size");
static_assert(sizeof(hknpHybridBroadPhase) == 160, "hknpHybridBroadPhase allocation size");
static_assert(sizeof(hknpDefaultBroadPhaseConfig) == 48, "hknpDefaultBroadPhaseConfig allocation size");
static_assert(sizeof(hknpNullShapeTagCodec) == 24, "hknpNullShapeTagCodec allocation size");
static_assert(sizeof(hknpCollisionDispatcher) == 208, "hknpCollisionDispatcher allocation size");
static_assert(sizeof(hknpDeactivationManager) == 200, "hknpDeactivationManager allocation size");
static_assert(sizeof(hknpConstraintAtomSolver) == 16, "hknpConstraintAtomSolver allocation size");
static_assert(sizeof(hknpMxContactSolver) == 16, "hknpMxContactSolver allocation size");
static_assert(sizeof(hknpStreamContactSolver) == 16, "hknpStreamContactSolver allocation size");
static_assert(sizeof(hknpModifierManager) == 1560, "hknpModifierManager allocation size");
static_assert(sizeof(hknpCollisionCacheManager) == 3136, "hknpCollisionCacheManager allocation size");
static_assert(sizeof(hknpDefaultModifierSet) == 232, "hknpDefaultModifierSet allocation size");
static_assert(sizeof(hknpSingleThreadedSimulation) == 8, "hknpSingleThreadedSimulation allocation size");
static_assert(sizeof(hknpMultithreadedSimulation) == 416, "hknpMultithreadedSimulation allocation size");
static_assert(sizeof(hknpPostCollideTask) == 32, "hknpPostCollideTask allocation size");
static_assert(sizeof(hknpPostSolveTask) == 32, "hknpPostSolveTask allocation size");
static_assert(sizeof(hknpCollisionQueryDispatcherBase) == 2016, "hknpCollisionQueryDispatcherBase allocation size");
}   // namespace ns_hknpWorld_ctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414bbf50  Havok/physics/physics/dynamics/world/hknpWorld.cpp:817
namespace ns_hknpWorld_dtor {
class hkMemoryAllocator
{
  public:
    virtual ~hkMemoryAllocator();
    virtual void *blockAlloc(int) = 0;
    virtual void blockFree(void *, int) = 0;
    virtual void *bufAlloc(int &) = 0;
    virtual void bufFree(void *, int) = 0;
};
struct hkContainerHeapAllocator
{
    struct Allocator;
    static __forceinline hkMemoryAllocator &get(const void *);
};
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
__forceinline hkMemoryAllocator &hkContainerHeapAllocator::get(const void *)
{
    return *reinterpret_cast<hkMemoryAllocator *>(&hkContainerHeapAllocator_s_alloc);
}

class hkBool
{
  public:
    unsigned char m_bool;
    __forceinline hkBool()
    {
    }
    __forceinline hkBool(bool value) : m_bool(value)
    {
    }
    __forceinline hkBool(const hkBool &other) : m_bool(other.m_bool)
    {
    }
    __forceinline void operator=(bool value)
    {
        m_bool = value;
    }
    __forceinline void operator=(const hkBool &other)
    {
        m_bool = other.m_bool;
    }
    __forceinline operator bool() const
    {
        return m_bool != 0;
    }
};

namespace hkTrait
{
template <bool Value> struct TraitBool
{
};
} // namespace hkTrait
template <class T> struct hkIsPodType
{
    typedef hkTrait::TraitBool<false> type;
};
template <> struct hkIsPodType<unsigned int>
{
    typedef hkTrait::TraitBool<true> type;
};
template <class T> struct hkIsPodType<T *>
{
    typedef hkTrait::TraitBool<true> type;
};
struct hkArrayUtil
{
    template <class T> static __forceinline void destruct(T *, int, hkTrait::TraitBool<true>)
    {
    }
    template <class T> static __forceinline void destruct(T *data, int count, hkTrait::TraitBool<false>)
    {
        for (int index = count - 1; index >= 0; --index)
            data[index].~T();
    }
};
class hkBaseObject
{
  public:
    __forceinline virtual ~hkBaseObject()
    {
    }
    virtual void __first_virtual_table_function__();
};
class hkClass;

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
  public:
    __forceinline virtual ~hkReferencedObject()
    {
    }
    virtual const hkClass *getClassType() const;

  protected:
    virtual void deleteThisReferencedObject() const;

  public:
    union {
        mutable long m_memSizeAndRefCount;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };

    __forceinline hkReferencedObject() : m_memSizeAndRefCount(0xffff0001)
    {
    }

    __forceinline void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                unsigned int updated = (previous & 0xffff0000u) | ((previous + 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) ==
                    static_cast<long>(previous))
                    break;
            }
        }
    }

    __forceinline void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            unsigned int updated;
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                updated = (previous & 0xffff0000u) | ((previous - 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) ==
                    static_cast<long>(previous))
                    break;
            }
            if ((updated & 0xffffu) == 0)
                deleteThisReferencedObject();
        }
    }
};

template <class T> class hkRefPtr
{
  public:
    T *m_ptr;
    __forceinline hkRefPtr() : m_ptr(0)
    {
    }
    __forceinline hkRefPtr(const hkRefPtr &other)
    {
        if (other.m_ptr)
            other.m_ptr->addReference();
        m_ptr = other.m_ptr;
    }
    __forceinline ~hkRefPtr()
    {
        if (m_ptr)
            m_ptr->removeReference();
        m_ptr = 0;
    }
    __forceinline T *operator->() const
    {
        return m_ptr;
    }
    __forceinline T *val() const
    {
        return m_ptr;
    }

    __forceinline hkRefPtr &operator=(T *pointer)
    {
        if (pointer)
            pointer->addReference();
        if (m_ptr)
            m_ptr->removeReference();
        m_ptr = pointer;
        return *this;
    }
};

template <class T> class hkArrayBase
{
  public:
    T *m_data;
    int m_size, m_capacityAndFlags;
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size, typename hkIsPodType<T>::type());
        m_size = 0;
    }
};
template <class T, class Allocator = hkContainerHeapAllocator> class hkArray : public hkArrayBase<T>
{
  public:
    __forceinline ~hkArray()
    {
        clearAndDeallocate();
    }
    __forceinline void clearAndDeallocate()
    {
        this->clear();
        if (this->m_capacityAndFlags >= 0)
            Allocator::get(this).bufFree(this->m_data, (this->m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = 0x80000000;
    }
};
struct __declspec(align(16)) hkVector4f
{
    __m128 m_quad;
};
typedef hkVector4f hkVector4;
struct __declspec(align(16)) hkSimdFloat32
{
    __m128 m_real;
};
struct hkAabb
{
    hkVector4f m_min, m_max;
};
template <class Enum, class Storage> struct hkEnum
{
    Storage m_storage;
};
template <class Storage, int Invalid, class Discriminant> struct hkHandle
{
    Storage m_value;
};
class hknpConstraintIdDiscriminant;
struct hknpBodyId
{
    unsigned int m_value;
};
struct hknpMotionId
{
    unsigned int m_value;
};
struct hknpContactSolverType
{
    enum Enum
    {
        CONTACT_SOLVER_NONE
    };
};
struct hknpWorldCinfo
{
    enum SimulationType
    {
        SIMULATION_NONE
    };
    enum LeavingBroadPhaseBehavior
    {
        LEAVING_NONE
    };
};
struct hknpShapeSignals
{
    enum MutationFlagsEnum
    {
        MUTATION_NONE
    };
};
class hknpWorld;
class hknpBodyManager;
class hknpMotionManager;
class hknpConstraintManager;
class hknpBody;
class hknpMotion;
class hknpConstraint;
class hkAabb16;
class hkStringPtr;
class hknpShape;
class hknpBodyCinfo;
class hknpMotionCinfo;
class hknpConstraintCinfo;
class hknpSolverData;
class hknpStepInput;
class hknpSimulationContext;
template <class T, class U> class hkMap
{
  public:
    struct Pair
    {
        T m_key;
        U m_value;
    };
    Pair *m_element;
    int m_numElems, m_hashMod;
};
template <class T> struct hkBitFieldStorage
{
    T m_words;
    int m_numBits;
};
template <class T> class hkBitFieldBase
{
  public:
    T m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int>>>
{
};
template <class T, unsigned N, class Allocator = hkContainerHeapAllocator>
class hkInplaceArrayAligned16 : public hkArray<T, Allocator>
{
  public:
    // The inline storage includes the headroom used to align its element buffer.
    unsigned char m_storage[sizeof(T) * N + 16];
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkMemoryRouter
{
  public:
    static __forceinline hkMemoryRouter &getInstance()
    {
        return *static_cast<hkMemoryRouter *>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }
    __forceinline hkMemoryAllocator &heap()
    {
        return **reinterpret_cast<hkMemoryAllocator **>(reinterpret_cast<char *>(this) + 0x58);
    }
};
static __forceinline void freeThreadBlock(void *block, int bytes)
{
    hkMemoryRouter::getInstance().heap().blockFree(block, bytes);
}
template <class T> static __forceinline void destroyThreadBlock(T *block, int bytes)
{
    if (block)
    {
        block->~T();
        freeThreadBlock(block, bytes);
    }
}
template <class T> static __forceinline void resetReference(T *&pointer)
{
    if (pointer)
    {
        pointer->removeReference();
        pointer = 0;
    }
}
template <class T> static __forceinline void resetReference(hkRefPtr<T> &pointer)
{
    pointer = 0;
}

class hknpWorld;
class __single_inheritance hknpWorldEx;
struct hknpMaterialId
{
    unsigned short m_value;
};
struct hknpBodyQualityId
{
    unsigned char m_value;
};
struct hknpEventType
{
    enum Enum
    {
        EVENT_NONE = 0
    };
};
typedef void (*hkWorldCallback)();
struct ElementHandle;
void SetIndexedTransformAndState(void *, void *, ElementHandle *);
void hknpWorldEx_removeBodiesWhichLeftTheBroadPhase();
struct hknpEventSignal;
struct hknpEventHandlerInput;
struct hknpEvent;
template <class A, class B> class hkSignal2
{
  public:
    void *m_slots;
    hkBool hkSignal2_unsubscribe_hknpWorldEx(hknpWorldEx *, void (hknpWorldEx::*)(A, B));
};
struct hknpEventSignal : hkSignal2<const hknpEventHandlerInput &, const hknpEvent &>
{
};
template <class A, class B, class C> class hkSignal3
{
  public:
    void *m_slots;
};
template <class Arg> class hkSignal1
{
  public:
    void *m_slots;
    template <class Object, class Method> hkBool unsubscribe(Object *, Method);
    hkBool hkSignal1_unsubscribe_hknpBodyQualityId(hknpWorldEx *, void (hknpWorldEx::*)(Arg));
    void fire(Arg);
};

class hkCriticalSection
{
  public:
    CRITICAL_SECTION m_section;
    __forceinline ~hkCriticalSection()
    {
        DeleteCriticalSection(&m_section);
    }
};
class hknpThreadSafetyCheck
{
  public:
    class ReadAccess
    {
        hknpThreadSafetyCheck *m_check;

      public:
        __forceinline explicit ReadAccess(hknpThreadSafetyCheck &check) : m_check(&check)
        {
            m_check->acquireReadAccess();
        }
        __forceinline ~ReadAccess()
        {
            m_check->releaseReadAccess();
        }

      private:
        ReadAccess(const ReadAccess &);
        ReadAccess &operator=(const ReadAccess &);
    };

    struct State
    {
        unsigned int m_numReaders : 5;
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    State m_state;
    hkCriticalSection m_criticalSection;
    bool m_enabled;
    void acquireReadAccess();
    void releaseReadAccess();
};
static_assert(sizeof(hknpThreadSafetyCheck) == 56, "thread safety layout");

class hkBlockStreamAllocator : public hkReferencedObject
{
};

class hkThreadLocalBlockStreamAllocator;
class hkBlockStreamBase
{
  public:
    struct Block;
    class Stream
    {
      public:
        hkBlockStreamAllocator *m_allocator;
        int m_numTotalElements;
        Stream *m_blockStreamPPU;
        bool m_partiallyFreed, m_zeroNewBlocks, m_isLocked, m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block *, 24> m_blocks;
        void clear(hkThreadLocalBlockStreamAllocator *__restrict);
    };
};
static_assert(sizeof(hkBlockStreamBase::Stream) == 256, "block stream layout");

class hkThreadLocalBlockStreamAllocator
{
  public:
    int m_threadId;
    hkBlockStreamAllocator *m_allocator;
    unsigned int m_numFreeBlocks;
    hkBlockStreamBase::Block *m_freeBlocks[8];
    __forceinline hkThreadLocalBlockStreamAllocator(hkBlockStreamAllocator *allocator)
    {
        m_allocator = allocator;
        m_numFreeBlocks = 0;
        m_threadId = -1;
    }
    __forceinline ~hkThreadLocalBlockStreamAllocator()
    {
        clear();
    }
    void clear();
};
static_assert(sizeof(hkThreadLocalBlockStreamAllocator) == 88, "thread allocator storage");

template <class T> class hkBlockStream : public hkBlockStreamBase::Stream
{
};
class hkIntSpaceUtil
{
  public:
    // members
    hkVector4 bitOffsetLow;  // 0x00
    hkVector4 bitOffsetHigh; // 0x10
    hkVector4 bitScale;      // 0x20
    hkVector4 bitScaleInv;   // 0x30
    hkAabb aabb;             // 0x40
};
class hknpBodyManager
{
  public:
    ~hknpBodyManager();
    enum class ScheduledBodyFlagsEnum : unsigned short; // To-Do

    class BodyIterator
    {
      public:
        // members
        hknpBodyManager *bodyManager; // 0x00
        int bodyIndex;                // 0x08
    };

    static_assert(sizeof(BodyIterator) == 0x10, "public layout");

    class PropertyBuffer
    {
      public:
        // members
        int bufferSize;       // 0x00
        int propertySize;     // 0x04
        hkBitField occupancy; // 0x08
        void *properties;     // 0x20
    };

    static_assert(sizeof(PropertyBuffer) == 0x28, "public layout");

    class ScheduledBodyChange
    {
      public:
        // members
        hknpBodyId bodyId;                                                 // 0x00
        hkEnum<ScheduledBodyFlagsEnum, unsigned short> scheduledBodyFlags; // 0x04
        unsigned int pendingAddIndex;                                      // 0x08
    };

    static_assert(sizeof(ScheduledBodyChange) == 0x0C, "public layout");

    // members
    hknpWorld *world;                                    // 0x00
    hknpMotionManager *motionManager;                    // 0x08
    hkArray<hknpBody> bodies;                            // 0x10
    bool bodyBufferIsUserOwned;                          // 0x20
    hknpBodyId firstFreeBodyId;                          // 0x24
    hkArray<hkAabb16> previousAabbs;                     // 0x28
    hkArray<hkStringPtr> bodyNames;                      // 0x38
    hkMap<unsigned short, PropertyBuffer *> propertyMap; // 0x48
    unsigned int numAllocatedBodies;                     // 0x58
    unsigned int numMarkedBodies;                        // 0x5C
    unsigned int peakBodyIndex;                          // 0x60
    hkArray<hknpBodyId> activeBodyIds;                   // 0x68
    hkArray<unsigned char> bodyIdToCellIndexMap;         // 0x78
    hkArray<ScheduledBodyChange> scheduledBodyChanges;   // 0x88
    hkArray<unsigned int> scheduledBodyChangeIndices;    // 0x98
    hkArray<hknpBodyId> bodiesToAddAsActive;             // 0xA8
    hkArray<hknpBodyId> bodiesToAddAsInactive;           // 0xB8
};
class hknpMotionManager
{
  public:
    ~hknpMotionManager();
    class CellData
    {
      public:
        // members
        hkArray<hknpMotionId> solverIdToMotionId; // 0x10
    };

    static_assert(sizeof(CellData) == 0x10, "public layout");

    // members
    hknpBodyManager *_bodyManager;       // 0x00
    hkArray<hknpMotion> _motions;        // 0x08
    bool _motionBufferIsUserOwned;       // 0x18
    hknpMotionId _firstFreeMotionId;     // 0x1C
    hknpMotionId _firstMarkedMotionId;   // 0x20
    unsigned int _numAllocatedMotions;   // 0x24
    unsigned int _numMarkedMotions;      // 0x28
    unsigned int _peakMotionIndex;       // 0x2C
    hkArray<CellData> _activeMotionGrid; // 0x30
    bool _isLocked;                      // 0x40
};
class hknpConstraintManager
{
  public:
    ~hknpConstraintManager();
    // members
    hknpWorld *world;                                                                            // 0x00
    hknpConstraint *constraintBuffer;                                                            // 0x08
    unsigned int capacity;                                                                       // 0x10
    bool constraintBufferIsUserOwned;                                                            // 0x14
    hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> firstDestroyedConstraintId; // 0x18
    hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> firstFreeConstraintId;      // 0x1C
    unsigned int numAllocatedConstraints;                                                        // 0x20
    unsigned int numDestroyedConstraints;                                                        // 0x24
    hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> peakConstraintId;           // 0x28
};
class hknpCollisionCacheManager
{
  public:
    void clear(hkThreadLocalBlockStreamAllocator *);
    ~hknpCollisionCacheManager();
};
class hknpDeactivationManager
{
  public:
    ~hknpDeactivationManager();
};
class hknpShapeManager
{
  public:
    ~hknpShapeManager();
    class MutableShapeInfo
    {
      public:
        // members
        hknpShapeManager *shapeManager;                                       // 0x00
        hknpShape *shape;                                                     // 0x08
        hkArray<hknpBodyId> bodyIds;                                          // 0x10
        hkEnum<hknpShapeSignals::MutationFlagsEnum, unsigned char> mutations; // 0x20
    };

    static_assert(sizeof(MutableShapeInfo) == 0x28, "public layout");

    // members
    hkArray<MutableShapeInfo *> mutableShapeInfos;     // 0x00
    hkArray<MutableShapeInfo *> freeMutableShapeInfos; // 0x10
    bool isAnyShapeMutated;                            // 0x20
};
class HavokReferenceOwner_1416a4cc0
{
  public:
    void ClearReference();
};
class hknpModifierManager
{
  public:
    __forceinline ~hknpModifierManager()
    {
        reinterpret_cast<HavokReferenceOwner_1416a4cc0 *>(this)->ClearReference();
    }
};
class HavokReferenceTable_1417698d0
{
  public:
    ~HavokReferenceTable_1417698d0();
};
class hkPrimaryCommandDispatcher
{
  public:
    __forceinline ~hkPrimaryCommandDispatcher()
    {
        reinterpret_cast<HavokReferenceTable_1417698d0 *>(this)->~HavokReferenceTable_1417698d0();
    }
};
class hknpCollisionQueryDispatcherBase;
class hknpCollisionDispatcher;
class hknpSimulation : public hkBaseObject
{
  public:
    virtual ~hknpSimulation();
};
class hknpSpaceSplitter : public hkBaseObject
{
  public:
    virtual ~hknpSpaceSplitter();
};
class hknpBroadPhase : public hkBaseObject
{
  public:
    virtual ~hknpBroadPhase();
};
class hknpContactConstraintSolver : public hkBaseObject
{
  public:
    virtual ~hknpContactConstraintSolver();
};
class hknpConstraintAtomSolver : public hkBaseObject
{
  public:
    virtual ~hknpConstraintAtomSolver();
};
class hknpPostCollideTask : public hkBaseObject
{
  public:
    virtual ~hknpPostCollideTask();
};
class hknpPostSolveTask : public hkBaseObject
{
  public:
    virtual ~hknpPostSolveTask();
};
class hknpActionManager : public hkReferencedObject
{
};
class hknpNullShapeTagCodec : public hkReferencedObject
{
};
class hknpShapeTagCodec : public hkReferencedObject
{
};
class hknpInternalCommandProcessor : public hkReferencedObject
{
};
class hkSecondaryCommandDispatcher : public hkReferencedObject
{
};
class hknpMotionPropertiesLibrary : public hkReferencedObject
{
};
class hknpMaterialLibrary : public hkReferencedObject
{
  public:
    hkSignal1<hknpMaterialId> m_materialAdded;
    hkSignal1<hknpMaterialId> m_materialModified;
};
class hknpBodyQualityLibrary : public hkReferencedObject
{
  public:
    hkSignal1<hknpBodyQualityId> m_qualityModified;
};
class hknpEventDispatcher : public hkReferencedObject
{
  public:
    hknpEventSignal &getSignal(hknpEventType::Enum);
};
class hknpWorldSignals
{
  public:
    ~hknpWorldSignals();
    class WorldDestroyedSignal : public hkSignal1<hknpWorld *>
    {
      public:
    };

    static_assert(sizeof(WorldDestroyedSignal) == 0x08, "public layout");

    class WorldShiftedSignal : public hkSignal2<hknpWorld *, const hkVector4 &>
    {
      public:
    };

    static_assert(sizeof(WorldShiftedSignal) == 0x08, "public layout");

    class BodyBufferFullSignal : public hkSignal2<hknpWorld *, hknpBodyManager *>
    {
      public:
    };

    static_assert(sizeof(BodyBufferFullSignal) == 0x08, "public layout");

    class BodyBufferChangedSignal : public hkSignal2<hknpWorld *, hknpBodyManager *>
    {
      public:
    };

    static_assert(sizeof(BodyBufferChangedSignal) == 0x08, "public layout");

    class BodyCreatedSignal : public hkSignal3<hknpWorld *, const hknpBodyCinfo *, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(BodyCreatedSignal) == 0x08, "public layout");

    class BodyAddedSignal : public hkSignal2<hknpWorld *, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(BodyAddedSignal) == 0x08, "public layout");

    class BodyRemovedSignal : public hkSignal2<hknpWorld *, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(BodyRemovedSignal) == 0x08, "public layout");

    class BodyDestroyedSignal : public hkSignal2<hknpWorld *, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(BodyDestroyedSignal) == 0x08, "public layout");

    class MotionBufferFullSignal : public hkSignal2<hknpWorld *, hknpMotionManager *>
    {
      public:
    };

    static_assert(sizeof(MotionBufferFullSignal) == 0x08, "public layout");

    class MotionBufferChangedSignal : public hkSignal2<hknpWorld *, hknpMotionManager *>
    {
      public:
    };

    static_assert(sizeof(MotionBufferChangedSignal) == 0x08, "public layout");

    class MotionCreatedSignal : public hkSignal3<hknpWorld *, const hknpMotionCinfo *, hknpMotionId>
    {
      public:
    };

    static_assert(sizeof(MotionCreatedSignal) == 0x08, "public layout");

    class MotionDestroyedSignal : public hkSignal2<hknpWorld *, hknpMotionId>
    {
      public:
    };

    static_assert(sizeof(MotionDestroyedSignal) == 0x08, "public layout");

    class StaticBodyMovedSignal : public hkSignal2<hknpWorld *, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(StaticBodyMovedSignal) == 0x08, "public layout");

    class BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *, hknpBodyId, bool>
    {
      public:
    };

    static_assert(sizeof(BodySwitchStaticDynamicSignal) == 0x08, "public layout");

    class BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *, hknpBodyId, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(BodyAttachToCompoundSignal) == 0x08, "public layout");

    class BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *, hknpBodyId, hknpMotionId>
    {
      public:
    };

    static_assert(sizeof(BodyDetachToCompoundSignal) == 0x08, "public layout");

    class BodyShapeSetSignal : public hkSignal3<hknpWorld *, hknpBodyId, hkRefPtr<const hknpShape> &>
    {
      public:
    };

    static_assert(sizeof(BodyShapeSetSignal) == 0x08, "public layout");

    class BodyChangedSignal : public hkSignal2<hknpWorld *, hknpBodyId>
    {
      public:
    };

    static_assert(sizeof(BodyChangedSignal) == 0x08, "public layout");

    class ConstraintBufferFullSignal : public hkSignal2<hknpWorld *, hknpConstraintManager *>
    {
      public:
    };

    static_assert(sizeof(ConstraintBufferFullSignal) == 0x08, "public layout");

    class ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *, hknpConstraintManager *>
    {
      public:
    };

    static_assert(sizeof(ConstraintBufferChangedSignal) == 0x08, "public layout");

    class ConstraintCreatedSignal : public hkSignal3<hknpWorld *, const hknpConstraintCinfo *,
                                                     hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant>>
    {
      public:
    };

    static_assert(sizeof(ConstraintCreatedSignal) == 0x08, "public layout");

    class ConstraintDestroyedSignal
        : public hkSignal2<hknpWorld *, hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant>>
    {
      public:
    };

    static_assert(sizeof(ConstraintDestroyedSignal) == 0x08, "public layout");

    class ConstraintEnabledSignal
        : public hkSignal2<hknpWorld *, hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant>>
    {
      public:
    };

    static_assert(sizeof(ConstraintEnabledSignal) == 0x08, "public layout");

    class ConstraintDisabledSignal
        : public hkSignal2<hknpWorld *, hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant>>
    {
      public:
    };

    static_assert(sizeof(ConstraintDisabledSignal) == 0x08, "public layout");

    class ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *, hknpConstraint *>
    {
      public:
    };

    static_assert(sizeof(ImmediateConstraintAddedSignal) == 0x08, "public layout");

    class PreCollideSignal : public hkSignal2<hknpWorld *, const hknpStepInput &>
    {
      public:
    };

    static_assert(sizeof(PreCollideSignal) == 0x08, "public layout");

    class PostCollideSignal : public hkSignal2<hknpWorld *, hknpSolverData *>
    {
      public:
    };

    static_assert(sizeof(PostCollideSignal) == 0x08, "public layout");

    class PreSolveSignal : public hkSignal2<hknpWorld *, hknpSolverData *>
    {
      public:
    };

    static_assert(sizeof(PreSolveSignal) == 0x08, "public layout");

    class PostSolveSignal : public hkSignal1<hknpWorld *>
    {
      public:
    };

    static_assert(sizeof(PostSolveSignal) == 0x08, "public layout");

    // members
    WorldDestroyedSignal worldDestroyed;                     // 0x00
    WorldShiftedSignal worldShifted;                         // 0x08
    BodyBufferFullSignal bodyBufferFull;                     // 0x10
    BodyBufferChangedSignal bodyBufferChanged;               // 0x18
    BodyCreatedSignal bodyCreated;                           // 0x20
    BodyAddedSignal bodyAdded;                               // 0x28
    BodyRemovedSignal bodyRemoved;                           // 0x30
    BodyDestroyedSignal bodyDestroyed;                       // 0x38
    MotionBufferFullSignal motionBufferFull;                 // 0x40
    MotionBufferChangedSignal motionBufferChanged;           // 0x48
    MotionCreatedSignal motionCreated;                       // 0x50
    MotionDestroyedSignal motionDestroyed;                   // 0x58
    StaticBodyMovedSignal staticBodyMoved;                   // 0x60
    BodySwitchStaticDynamicSignal bodySwitchStaticDynamic;   // 0x68
    BodyAttachToCompoundSignal bodyAttached;                 // 0x70
    BodyDetachToCompoundSignal bodyDetached;                 // 0x78
    BodyShapeSetSignal bodyShapeChanged;                     // 0x80
    BodyChangedSignal bodyChanged;                           // 0x88
    ConstraintBufferFullSignal constraintBufferFull;         // 0x90
    ConstraintBufferChangedSignal constraintBufferChanged;   // 0x98
    ConstraintCreatedSignal constraintCreated;               // 0xA0
    ConstraintDestroyedSignal constraintDestroyed;           // 0xA8
    ConstraintEnabledSignal constraintEnabled;               // 0xB0
    ConstraintDisabledSignal constraintDisabled;             // 0xB8
    ImmediateConstraintAddedSignal immediateConstraintAdded; // 0xC0
    PreCollideSignal preCollide;                             // 0xC8
    PostCollideSignal postCollide;                           // 0xD0
    PreSolveSignal preSolve;                                 // 0xD8
    PostSolveSignal postSolve;                               // 0xE0
};

struct __declspec(align(16)) hknpSolverVelocity
{
    float m_linearVelocity[4];
    float m_angularVelocity[4];
};
struct __declspec(align(16)) hknpSolverSumVelocity
{
    float m_linearVelocity[4];
    float m_angularVelocity[4];
};
static_assert(sizeof(hknpSolverVelocity) == 32, "solver velocity storage");
template <> struct hkIsPodType<hknpSolverVelocity>
{
    typedef hkTrait::TraitBool<true> type;
};
template <> struct hkIsPodType<hknpSolverSumVelocity>
{
    typedef hkTrait::TraitBool<true> type;
};

class __declspec(align(16)) hknpWorld : public hkReferencedObject
{
  public:
    enum SimulationStage
    {
        STAGE_NONE
    };
    virtual ~hknpWorld();
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    hknpModifierManager *m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator *m_stepLocalStreamAllocator;
    hknpSimulation *m_simulation;
    hknpSpaceSplitter *m_spaceSplitter;
    hknpBroadPhase *m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager *m_collisionCacheManager;
    hknpCollisionDispatcher *m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase *m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    hkBlockStream<char> m_lastFrameContactData;
    hknpContactSolverType::Enum m_contactSolverType;
    hknpContactConstraintSolver *m_contactSolver;
    hknpConstraintAtomSolver *m_constraintAtomSolver;
    hknpSolverInfo m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager *m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    hknpWorldSignals m_signals;
    hkPrimaryCommandDispatcher *m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    unsigned __int64 m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    hkBitField m_dirtyMaterials;
    hkBitField m_dirtyQualities;
    hknpShapeManager m_shapeManager;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec *m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    hknpPostCollideTask *m_postCollideTask;
    hknpPostSolveTask *m_postSolveTask;
    hkEnum<SimulationStage, unsigned int> m_simulationStage;
    hknpSimulationContext *m_simulationContext;
    hknpActionManager *m_actionManager;
    hkEnum<hknpWorldCinfo::SimulationType, unsigned char> m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior, unsigned char> m_leavingBroadPhaseBehavior;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    __forceinline hknpEventDispatcher *getEventDispatcher() const
    {
        hknpThreadSafetyCheck::ReadAccess access(m_threadSafetyCheck);
        return m_eventDispatcher.val();
    }
};
class hknpWorldEx
{
  public:
    void hknpWorldEx_freezeBodiesWhichLeftTheBroadPhase(const hknpEventHandlerInput &, const hknpEvent &);
    void hknpWorldEx_removeBodiesWhichLeftTheBroadPhase(const hknpEventHandlerInput &, const hknpEvent &);
    void onMaterialModifiedSignal(hknpMaterialId);
    void onMaterialAddedSignal(hknpMaterialId);
    void onQualityModifiedSignal(hknpBodyQualityId);
};

// src: PC_PDB_2019 0x1414bbf50
hknpWorld::~hknpWorld()
{
    m_threadSafetyCheck.acquireReadAccess();
    m_threadSafetyCheck.releaseReadAccess();
    getEventDispatcher()
        ->getSignal(static_cast<hknpEventType::Enum>(12))
        .hkSignal2_unsubscribe_hknpWorldEx(reinterpret_cast<hknpWorldEx *>(this), &hknpWorldEx::hknpWorldEx_freezeBodiesWhichLeftTheBroadPhase);
    getEventDispatcher()
        ->getSignal(static_cast<hknpEventType::Enum>(12))
        .hkSignal2_unsubscribe_hknpWorldEx(reinterpret_cast<hknpWorldEx *>(this), &hknpWorldEx::hknpWorldEx_removeBodiesWhichLeftTheBroadPhase);
    m_materialLibrary->m_materialModified.unsubscribe(this,
                                                      &hknpWorldEx::onMaterialModifiedSignal);
    m_materialLibrary->m_materialAdded.unsubscribe(this,
                                                   &hknpWorldEx::onMaterialAddedSignal);
    m_qualityLibrary->m_qualityModified.hkSignal1_unsubscribe_hknpBodyQualityId(reinterpret_cast<hknpWorldEx *>(this),
                                                      &hknpWorldEx::onQualityModifiedSignal);
    m_signals.worldDestroyed.fire(this);
    if (m_collisionQueryDispatcher)
        freeThreadBlock(m_collisionQueryDispatcher, 0x7e0);
    hknpActionManager *actionManager = m_actionManager;
    m_collisionQueryDispatcher = 0;
    if (actionManager)
    {
        actionManager->removeReference();
        m_actionManager = 0;
    }
    delete m_postCollideTask;
    m_postCollideTask = 0;
    delete m_postSolveTask;
    m_postSolveTask = 0;
    {
        hkThreadLocalBlockStreamAllocator tlAllocator(m_persistentStreamAllocator.val());
        if (m_collisionCacheManager)
        {
            m_collisionCacheManager->clear(&tlAllocator);
            destroyThreadBlock(m_collisionCacheManager, 0xc40);
        }
        m_lastFrameContactData.clear(&tlAllocator);
        resetReference(m_defaultModifierSet);
        delete m_simulation;
        m_simulation = 0;
        delete m_broadPhase;
        if (m_collisionDispatcher)
            freeThreadBlock(m_collisionDispatcher, 0xd0);
        delete m_spaceSplitter;
        destroyThreadBlock(m_modifierManager, 0x618);
        delete m_constraintAtomSolver;
        delete m_contactSolver;
        tlAllocator.clear();
    }
    m_solverVelocities.clearAndDeallocate();
    m_solverSumVelocities.clearAndDeallocate();
    resetReference(m_nullShapeTagCodec);
    destroyThreadBlock(m_deactivationManager, 0xc8);
    destroyThreadBlock(m_commandDispatcher, 0x38);
    resetReference(m_persistentStreamAllocator);
}

static_assert(sizeof(hknpWorld) == 1744, "world layout");
static_assert(offsetof(hknpWorld, m_bodyManager) == 16, "world field m_bodyManager");
static_assert(offsetof(hknpWorld, m_motionManager) == 216, "world field m_motionManager");
static_assert(offsetof(hknpWorld, m_constraintManager) == 288, "world field m_constraintManager");
static_assert(offsetof(hknpWorld, m_modifierManager) == 336, "world field m_modifierManager");
static_assert(offsetof(hknpWorld, m_persistentStreamAllocator) == 344, "world field m_persistentStreamAllocator");
static_assert(offsetof(hknpWorld, m_stepLocalStreamAllocator) == 352, "world field m_stepLocalStreamAllocator");
static_assert(offsetof(hknpWorld, m_simulation) == 360, "world field m_simulation");
static_assert(offsetof(hknpWorld, m_spaceSplitter) == 368, "world field m_spaceSplitter");
static_assert(offsetof(hknpWorld, m_broadPhase) == 376, "world field m_broadPhase");
static_assert(offsetof(hknpWorld, m_intSpaceUtil) == 384, "world field m_intSpaceUtil");
static_assert(offsetof(hknpWorld, m_collisionTolerance) == 480, "world field m_collisionTolerance");
static_assert(offsetof(hknpWorld, m_collisionCacheManager) == 496, "world field m_collisionCacheManager");
static_assert(offsetof(hknpWorld, m_collisionDispatcher) == 504, "world field m_collisionDispatcher");
static_assert(offsetof(hknpWorld, m_collisionQueryDispatcher) == 512, "world field m_collisionQueryDispatcher");
static_assert(offsetof(hknpWorld, m_contactCachingEnabled) == 520, "world field m_contactCachingEnabled");
static_assert(offsetof(hknpWorld, m_lastFrameContactData) == 528, "world field m_lastFrameContactData");
static_assert(offsetof(hknpWorld, m_contactSolverType) == 784, "world field m_contactSolverType");
static_assert(offsetof(hknpWorld, m_contactSolver) == 792, "world field m_contactSolver");
static_assert(offsetof(hknpWorld, m_constraintAtomSolver) == 800, "world field m_constraintAtomSolver");
static_assert(offsetof(hknpWorld, m_solverInfo) == 816, "world field m_solverInfo");
static_assert(offsetof(hknpWorld, m_enableSolverDynamicScheduling) == 1136,
              "world field m_enableSolverDynamicScheduling");
static_assert(offsetof(hknpWorld, m_solverVelocities) == 1144, "world field m_solverVelocities");
static_assert(offsetof(hknpWorld, m_solverSumVelocities) == 1160, "world field m_solverSumVelocities");
static_assert(offsetof(hknpWorld, m_deactivationEnabled) == 1176, "world field m_deactivationEnabled");
static_assert(offsetof(hknpWorld, m_deactivationManager) == 1184, "world field m_deactivationManager");
static_assert(offsetof(hknpWorld, m_deleteCachesOnDeactivation) == 1192, "world field m_deleteCachesOnDeactivation");
static_assert(offsetof(hknpWorld, m_signals) == 1200, "world field m_signals");
static_assert(offsetof(hknpWorld, m_commandDispatcher) == 1432, "world field m_commandDispatcher");
static_assert(offsetof(hknpWorld, m_traceDispatcher) == 1440, "world field m_traceDispatcher");
static_assert(offsetof(hknpWorld, m_userData) == 1448, "world field m_userData");
static_assert(offsetof(hknpWorld, m_gravity) == 1456, "world field m_gravity");
static_assert(offsetof(hknpWorld, m_defaultModifierSet) == 1472, "world field m_defaultModifierSet");
static_assert(offsetof(hknpWorld, m_materialLibrary) == 1480, "world field m_materialLibrary");
static_assert(offsetof(hknpWorld, m_motionPropertiesLibrary) == 1488, "world field m_motionPropertiesLibrary");
static_assert(offsetof(hknpWorld, m_qualityLibrary) == 1496, "world field m_qualityLibrary");
static_assert(offsetof(hknpWorld, m_dirtyMaterials) == 1504, "world field m_dirtyMaterials");
static_assert(offsetof(hknpWorld, m_dirtyQualities) == 1528, "world field m_dirtyQualities");
static_assert(offsetof(hknpWorld, m_shapeManager) == 1552, "world field m_shapeManager");
static_assert(offsetof(hknpWorld, m_shapeTagCodec) == 1592, "world field m_shapeTagCodec");
static_assert(offsetof(hknpWorld, m_nullShapeTagCodec) == 1600, "world field m_nullShapeTagCodec");
static_assert(offsetof(hknpWorld, m_eventDispatcher) == 1608, "world field m_eventDispatcher");
static_assert(offsetof(hknpWorld, m_internalPhysicsCommandDispatcher) == 1616,
              "world field m_internalPhysicsCommandDispatcher");
static_assert(offsetof(hknpWorld, m_consistencyChecksEnabled) == 1624, "world field m_consistencyChecksEnabled");
static_assert(offsetof(hknpWorld, m_postCollideTask) == 1632, "world field m_postCollideTask");
static_assert(offsetof(hknpWorld, m_postSolveTask) == 1640, "world field m_postSolveTask");
static_assert(offsetof(hknpWorld, m_simulationStage) == 1648, "world field m_simulationStage");
static_assert(offsetof(hknpWorld, m_simulationContext) == 1656, "world field m_simulationContext");
static_assert(offsetof(hknpWorld, m_actionManager) == 1664, "world field m_actionManager");
static_assert(offsetof(hknpWorld, m_simulationType) == 1672, "world field m_simulationType");
static_assert(offsetof(hknpWorld, m_mergeEventsBeforeDispatch) == 1673, "world field m_mergeEventsBeforeDispatch");
static_assert(offsetof(hknpWorld, m_leavingBroadPhaseBehavior) == 1674, "world field m_leavingBroadPhaseBehavior");
static_assert(offsetof(hknpWorld, m_threadSafetyCheck) == 1680, "world field m_threadSafetyCheck");
}   // namespace ns_hknpWorld_dtor

// @f4 0x1414bc970  Havok/physics/physics/dynamics/world/hknpWorld.cpp:738
namespace ns_hknpWorld_getCinfo {
struct hkVector4f {
    __m128 m_quad;
    __forceinline void operator=(const hkVector4f& o) { m_quad = o.m_quad; }
};

struct hkSimdFloat32 {
    __m128 m_real;
};

struct hkReferencedObject {
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void deleteThis() = 0;

    union RefCount {
        struct {
            unsigned int m_referenceCount : 16;
            unsigned int m_memSizeAndFlags : 16;
        };
        long m_atomic;
    };
    mutable RefCount m_ref;

    __forceinline void addReference() const {
        if (m_ref.m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_ref.m_atomic;
                long diff = (oldVal + 1) ^ oldVal;
                newVal = (diff & 0xffff) ^ oldVal;
            } while (_InterlockedCompareExchange(&m_ref.m_atomic, newVal, oldVal) != oldVal);
        }
    }

    __forceinline void removeReference() const {
        if (m_ref.m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_ref.m_atomic;
                long diff = (oldVal - 1) ^ oldVal;
                newVal = (diff & 0xffff) ^ oldVal;
            } while (_InterlockedCompareExchange(&m_ref.m_atomic, newVal, oldVal) != oldVal);
            if ((unsigned short)newVal == 0) {
                const_cast<hkReferencedObject*>(this)->deleteThis();
            }
        }
    }
};

template <typename T>
struct hkRefPtr {
    T* m_pntr;

    __forceinline void operator=(const hkRefPtr<T>& other) {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = other.m_pntr;
    }
    __forceinline void operator=(T* e) {
        if (e) {
            e->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }
};

struct hknpReadLock {
    hknpThreadSafetyCheck* m_check;
    __forceinline hknpReadLock(const hknpThreadSafetyCheck& c) : m_check(const_cast<hknpThreadSafetyCheck*>(&c)) {
        m_check->acquireReadAccess();
    }
    __forceinline ~hknpReadLock() {
        m_check->releaseReadAccess();
    }
};

struct hknpMaterialLibrary : public hkReferencedObject {};
struct hknpMotionPropertiesLibrary : public hkReferencedObject {};
struct hknpBodyQualityLibrary : public hkReferencedObject {};
struct hknpCollisionFilter : public hkReferencedObject {};
struct hknpBroadPhaseConfig : public hkReferencedObject {};

struct hknpSimulationContext {
    unsigned char m_fields[0x5e8];
    hknpCollisionFilter* m_collisionFilter;
};

struct hknpSolverInfo {
    unsigned char m_fields[0x94];
    unsigned int m_solverIterations;
};

class hkBlockStreamAllocator;
struct __declspec(align(16)) hknpWorldCinfo {
    int m_bodyBufferCapacity;
    unsigned int m_r0[3];
    int m_motionBufferCapacity;
    unsigned int m_r1[3];
    int m_constraintBufferCapacity;
    unsigned int m_r2[3];
    hkBlockStreamAllocator* m_persistentStreamAllocator;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_bodyQualityLibrary;
    unsigned char m_simulationType;
    unsigned char m_r3[15];
    hkVector4f m_gravity;
    unsigned char m_enableDeactivation;
    unsigned char m_enableWelding;
    unsigned char m_enableContactCaching;
    unsigned char m_r4[13];
    hkVector4f m_broadPhaseAabbMin;
    hkVector4f m_broadPhaseAabbMax;
    unsigned char m_r5[8];
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;
    hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
    float m_collisionTolerance;
    unsigned int m_r6[2];
    int m_solverTau;
    float m_solverDamp;
    int m_solverMicrosteps;
    int m_solverIterations;
    int m_maxApproachVelocity;
    unsigned int m_r7;
    unsigned char m_enableSolverDynamicScheduling;
    unsigned char m_r8[3];
    int m_unitScale;
};

class hknpWorld {
public:
    unsigned char m_f0[0x2c];
    int m_bodyCapacityAndFlags;
    unsigned char m_f1[0xbc];
    int m_motionCapacityAndFlags;
    unsigned char m_f2[0x40];
    int m_constraintCapacity;
    unsigned char m_f3[0x1c];
    hknpSimulationContext* m_simContext;
    hkBlockStreamAllocator* m_persistentStreamAllocator;
    unsigned char m_f4[0x60];
    hkVector4f m_broadPhaseAabbMin;
    hkVector4f m_broadPhaseAabbMax;
    hkSimdFloat32 m_collisionTolerance;
    unsigned char m_f5[0x18];
    unsigned char m_enableDeactivation;
    unsigned char m_f6[0x127];
    int m_solverTau;
    unsigned char m_f7[0xc];
    hkSimdFloat32 m_solverDamp;
    unsigned char m_f8[0x94];
    int m_solverMicrosteps;
    unsigned int m_solverInfo_m_invNumSteps;
    int m_solverIterations;
    unsigned int m_f10[2];
    int m_maxApproachVelocity;
    unsigned char m_f11[0x9c];
    unsigned char m_enableSolverDynamicScheduling;
    unsigned char m_f12[7];
    hknpSolverInfo* m_solverInfo;
    unsigned char m_f13[0x108];
    hkVector4f m_gravity;
    unsigned char m_f14[8];
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_bodyQualityLibrary;
    unsigned char m_f15[0x58];
    hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
    hkRefPtr<hknpBroadPhaseConfig> m_defaultBroadPhaseConfig;
    unsigned char m_f16[0x40];
    unsigned char m_simulationType;
    unsigned char m_enableWelding;
    unsigned char m_enableContactCaching;
    unsigned char m_f17[5];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void getCinfo(hknpWorldCinfo& cinfo) const;
};

// src: PC_PDB_2019 0x1414bc970
void hknpWorld::getCinfo(hknpWorldCinfo& cinfo) const {
    hknpReadLock lock(m_threadSafetyCheck);
    cinfo.m_bodyBufferCapacity = m_bodyCapacityAndFlags & 0x3fffffff;
    cinfo.m_motionBufferCapacity = m_motionCapacityAndFlags & 0x3fffffff;
    cinfo.m_constraintBufferCapacity = m_constraintCapacity;
    cinfo.m_persistentStreamAllocator = m_persistentStreamAllocator;
    cinfo.m_materialLibrary = m_materialLibrary;
    cinfo.m_motionPropertiesLibrary = m_motionPropertiesLibrary;
    cinfo.m_bodyQualityLibrary = m_bodyQualityLibrary;
    cinfo.m_enableWelding = m_enableWelding;
    cinfo.m_simulationType = m_simulationType;
    cinfo.m_broadPhaseAabbMin = m_broadPhaseAabbMin;
    cinfo.m_broadPhaseAabbMax = m_broadPhaseAabbMax;
    cinfo.m_collisionFilter = m_simContext->m_collisionFilter;
    cinfo.m_collisionTolerance = _mm_cvtss_f32(m_collisionTolerance.m_real);
    cinfo.m_enableDeactivation = m_enableDeactivation;
    cinfo.m_unitScale = m_solverInfo->m_solverIterations;
    cinfo.m_enableSolverDynamicScheduling = m_enableSolverDynamicScheduling;
    cinfo.m_gravity = m_gravity;
    cinfo.m_solverTau = m_solverTau;
    cinfo.m_solverDamp = _mm_cvtss_f32(m_solverDamp.m_real);
    cinfo.m_maxApproachVelocity = m_maxApproachVelocity;
    cinfo.m_solverMicrosteps = m_solverMicrosteps;
    cinfo.m_solverIterations = m_solverIterations;
    if (m_broadPhaseConfig.m_pntr == m_defaultBroadPhaseConfig.m_pntr) {
        cinfo.m_broadPhaseConfig = 0;
    } else {
        cinfo.m_broadPhaseConfig = m_broadPhaseConfig;
    }
    cinfo.m_enableContactCaching = m_enableContactCaching;

}
}   // namespace ns_hknpWorld_getCinfo

// @f4 0x1414bcd90  Havok/physics/physics/dynamics/world/hknpWorld.cpp:2840
namespace ns_hknpWorld_generateCollideTasks {
extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream__m_instance: the thread-local monitor stream slot

// src: Havok 2014.1.0 SDK, hkMonitorStream.h / hkMonitorStream.inl
class hkMonitorStream
{
public:
    struct TimerCommand
    {
        __forceinline void setTime()
        {
            m_time0 = static_cast<unsigned int>(__rdtsc());
        }

        const char* m_commandAndMonitor;
        unsigned int m_time0;
        unsigned int m_time1;
    };

    static hkMonitorStream* getInstancePtr()
    {
        return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    __forceinline hkBool memoryAvailable()
    {
        return m_end.val() < m_capacityMinus16.val();
    }

    void timerCommand(const char* command)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end.val());
            h->m_commandAndMonitor = command;
            h->setTime();
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

// src: PDB 1.10.155 (class, the write and release access calls; the size, 0x38)
class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_unknown000[0x38];
};

class hknpWriteAccessGuard
{
public:
    hknpWriteAccessGuard(hknpThreadSafetyCheck& check) : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }

    hknpThreadSafetyCheck& m_check;
};

// src: Havok 2014.1.0 SDK, hkTask.h
class hkTask : public hkReferencedObject
{
public:
    virtual void process() = 0;
};

// src: Havok 2014.1.0 SDK, hkTaskGraph.h (the task array and its entry; the dependency array is a gap named by its offset)
struct hkTaskGraph
{
    struct TaskInfo
    {
        hkRefPtr<hkTask> m_task;
        int m_multiplicity;
    };

    hkArray<TaskInfo, hkContainerHeapAllocator> m_tasks;
    unsigned char m_unknown010[0x10];
};

struct hknpStepInput;
class hknpSolverData;
class hknpWorld;

// src: PDB 1.10.155 (class, the base and the world and solver data pointers; the size, 0x20)
class hknpPostCollideTask : public hkTask
{
public:
    const hknpWorld* m_world;
    hknpSolverData* m_solverData;
};

// src: PDB 1.10.155 (class, the task graph pointer; the rest is a gap named by its offset; the size, 0x2fb0)
class hknpSimulationContext
{
public:
    hkTaskGraph* m_taskGraph;
};

// src: PDB 1.10.155 (class, the simulation context pointer; the rest is a gap named by its offset; the size, 0x160)
class hknpSolverData
{
public:
    unsigned char m_unknown000[0x150];
    hknpSimulationContext* m_simulationContext;
};

// src: PDB 1.10.155 (class, the destructor and collide slots; the size, 0x8)
class hknpSimulation
{
public:
    virtual ~hknpSimulation();
    virtual void collide(hknpSimulationContext& simulationContext, hknpSolverData*& solverDataOut) = 0;
};

// src: PDB 1.10.155 (class, the stage enumeration, the simulation, the post-collide task, the stage, the simulation context and the thread safety check; the size, 0x6d0; untouched ranges are gaps named by their offset)
class hknpWorld
{
public:
    enum SimulationStage
    {
        SIMULATION_DONE = 1,
        SIMULATION_PRE_COLLIDE = 2,
        SIMULATION_COLLIDE = 4,
        SIMULATION_POST_COLLIDE = 8,
        SIMULATION_PRE_SOLVE = 0x10,
        SIMULATION_SOLVE = 0x20,
        SIMULATION_POST_SOLVE = 0x40
    };

    void generateCollideTasks(const hknpStepInput& stepInput, hkTaskGraph* taskGraph, hknpSolverData*& solverDataOut);

    unsigned char m_unknown000[0x168];
    hknpSimulation* m_simulation;
    unsigned char m_unknown170[0x4f0];
    hknpPostCollideTask* m_postCollideTask;
    unsigned char m_unknown668[8];
    hkEnum<SimulationStage, unsigned int> m_simulationStage;
    unsigned char m_unknown674[4];
    hknpSimulationContext* m_simulationContext;
    unsigned char m_unknown680[0x10];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PDB 1.10.155 (class, the base and the pre-collide member)
class hknpWorldEx : public hknpWorld
{
public:
    void preCollide(const hknpStepInput& stepInput);
};

// src: PC_PDB_2019 0x1414bcd90
void hknpWorld::generateCollideTasks(const hknpStepInput& stepInput, hkTaskGraph* taskGraph, hknpSolverData*& solverDataOut)
{
    hknpWriteAccessGuard access(m_threadSafetyCheck);

    hkMonitorStream* monitorStream = hkMonitorStream::getInstancePtr();   // Q14: the thread monitor stream, kept for the bytes (the PDB lists no such local); 551 B with it (exact), 544 B without
    monitorStream->timerCommand("TtCollide");

    switch (m_simulationStage)
    {
    case SIMULATION_DONE:
        static_cast<hknpWorldEx*>(this)->preCollide(stepInput);
        m_simulationStage = SIMULATION_COLLIDE;
    case SIMULATION_COLLIDE:
        {
            hknpSolverData* solverData;
            m_simulationContext->m_taskGraph = taskGraph;
            m_simulation->collide(*m_simulationContext, solverData);
            if (taskGraph->m_tasks.getSize() != 0)
                break;
            solverData->m_simulationContext = m_simulationContext;
            m_postCollideTask->m_world = this;
            m_postCollideTask->m_solverData = solverData;
            hknpPostCollideTask* taskObject = m_postCollideTask;   // Q14: the post-collide task pointer, kept for the bytes (the PDB lists no such local); 551 B with it (exact), 535 B without
            hkTaskGraph::TaskInfo& entry = taskGraph->m_tasks.expandOne();
            entry.m_task = taskObject;
            entry.m_multiplicity = 1;
            m_simulationStage = SIMULATION_POST_COLLIDE;
        }
        break;
    case SIMULATION_POST_COLLIDE:
        solverDataOut = m_postCollideTask->m_solverData;
        break;
    }

    monitorStream->timerCommand("EtCollide");
}
}   // namespace ns_hknpWorld_generateCollideTasks

// @f4 0x1414bcfc0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:3039
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_TIMER_BEGIN2")
#pragma push_macro("HK_TIMER_END2")
#pragma push_macro("HK_TIMER_NAMED_END2")
namespace ns_hknpWorld_generateSolveTasks {
// flags: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpSolverData;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpEventDispatcher;
class hkPrimaryCommandDispatcher;
class hknpWorld;
class hkTask;

extern unsigned long hkMonitorStream_m_instance; // hkMonitorStream__m_instance

// src: Havok 2014.1.0 SDK, hkMonitorStream.h
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;

        __forceinline void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };

    static hkMonitorStream* getInstancePtr()
    {
        return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    __forceinline char* getEnd()
    {
        return m_end.val();
    }

    __forceinline char* getCapacityMinus16()
    {
        return m_capacityMinus16.val();
    }

    __forceinline hkBool memoryAvailable()
    {
        return getEnd() < getCapacityMinus16();
    }

    __forceinline void setEnd(char* ptr)
    {
        m_end = ptr;
    }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

// src: Havok 2014.1.0 SDK, hkMonitorStream.inl
#define HK_TIMER_BEGIN2(STREAM, NAME, OBJECT) { if ((STREAM).memoryAvailable()) { hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = "T" "t" NAME; h->setTime(); (STREAM).setEnd((char*)(h + 1)); } }
#define HK_TIMER_END2(STREAM) { if ((STREAM).memoryAvailable()) { hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = "E" "t"; h->setTime(); (STREAM).setEnd((char*)(h + 1)); } }
#define HK_TIMER_NAMED_END2(STREAM, NAME) { if ((STREAM).memoryAvailable()) { hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = "E" "t" NAME; h->setTime(); (STREAM).setEnd((char*)(h + 1)); } }


class hkTask : public hkReferencedObject
{
};

struct hknpPostSolveTask : public hkTask
{
    hknpWorld* m_world;
    hknpSolverData* m_solverData;
};

// src: Havok 2014.1.0 SDK, hkTaskGraph.h
struct hkTaskGraph
{
    struct TaskIdDiscriminant {};
    typedef hkHandle<hkUint16, 0xffff, TaskIdDiscriminant> TaskId;

    struct TaskInfo
    {
        hkRefPtr<hkTask> m_task;
        int m_multiplicity;
    };

    struct Dependency
    {
        TaskId m_parentId;
        TaskId m_childId;
    };

    __forceinline TaskId addTask(hkTask* task, int multiplicity = 1)
    {
        TaskId taskId(m_tasks.getSize());
        TaskInfo& taskInfo = m_tasks.expandOne();
        taskInfo.m_task = task;
        taskInfo.m_multiplicity = multiplicity;
        return taskId;
    }

    hkArray<TaskInfo, hkContainerHeapAllocator> m_tasks;
    hkArray<Dependency, hkContainerHeapAllocator> m_dependencies;
};

class hknpSimulation
{
public:
    virtual ~hknpSimulation();
    virtual void collide(hknpSimulationContext& simulationContext, hknpSolverData*& solverData) = 0;
    virtual void solve(hknpSimulationContext& simulationContext, hknpSolverData* solverData) = 0;
    virtual void checkConsistency(hknpWorld* world, int level);
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    uint8_t unk000[0x38];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

class hknpDeactivationManager
{
public:
    void clearAndTrackIslandForDeactivatingCaches();
};

class hknpEventDispatcher : public hkReferencedObject
{
public:
    void beginDispatch(hknpSolverData* solverData, hknpSimulationThreadContext* tl)
    {
        m_solverData = solverData;
        m_simulationThreadContext = tl;
    }

    void endDispatch()
    {
        m_solverData = 0;
        m_simulationThreadContext = 0;
    }

    uint8_t unk010[0x18 - 0x10];
    hknpSolverData* m_solverData;
    uint8_t unk020[0x28 - 0x20];
    hknpSimulationThreadContext* m_simulationThreadContext;
};

class hknpInternalCommandProcessor : public hkReferencedObject
{
public:
    void beginDispatch(hknpSolverData* solverData, hknpSimulationThreadContext* tl)
    {
        m_solverData = solverData;
        m_simulationThreadContext = tl;
    }

    void endDispatch()
    {
        m_solverData = 0;
        m_simulationThreadContext = 0;
    }

    uint8_t unk010[0x18 - 0x10];
    hknpSolverData* m_solverData;
    hknpSimulationThreadContext* m_simulationThreadContext;
};

class hknpSimulationContext
{
public:
    hknpSimulationThreadContext* getThreadContext();
    void dispatchPostCollideCommands(hkPrimaryCommandDispatcher* dispatcher, hknpEventDispatcher* eventDispatcher);

    hkTaskGraph* m_taskGraph;
};

class hknpSimulationThreadContext
{
public:
    hknpWorld* m_world;
};

class hknpSolverData
{
public:
    uint8_t unk000[0x150];
    hknpSimulationContext* m_simulationContext;
};

class hknpWorld
{
public:
    enum SimulationStage
    {
        SimulationStage_1 = 1,
        SimulationStage_8 = 8,
        SimulationStage_16 = 16,
        SimulationStage_32 = 32,
        SimulationStage_64 = 64
    };

    void generateSolveTasks(hknpSolverData*& solverData, hkTaskGraph* taskGraph);

    uint8_t unk000[0x168];
    hknpSimulation* m_simulation;
    uint8_t unk170[0x4a0 - 0x170];
    hknpDeactivationManager* m_deactivationManager;
    uint8_t unk4a8[0x598 - 0x4a8];
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    uint8_t unk5a0[0x648 - 0x5a0];
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    uint8_t unk658[0x668 - 0x658];
    hknpPostSolveTask* m_postSolveTask;
    hkEnum<SimulationStage, unsigned int> m_simulationStage;
    hknpSimulationContext* m_simulationContext;
    uint8_t unk680[0x690 - 0x680];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpWorldEx : public hknpWorld
{
public:
    void preSolve(hknpSolverData* solverData);
};

// src: PC_PDB_2019 0x1414bcfc0
void hknpWorld::generateSolveTasks(hknpSolverData*& solverData, hkTaskGraph* taskGraph)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);

    hkMonitorStream* stream = hkMonitorStream::getInstancePtr();
    HK_TIMER_BEGIN2(*stream, "Solve", 0);

    switch (m_simulationStage)
    {
    case SimulationStage_8:
    {
        static_cast<hknpWorldEx*>(this)->preSolve(solverData);
        m_simulationStage = SimulationStage_16;
    }
    case SimulationStage_16:
    case SimulationStage_32:
    {
        m_deactivationManager->clearAndTrackIslandForDeactivatingCaches();

        hknpSimulationContext* simulationContext = solverData->m_simulationContext; // read again after calls; without it 741 bytes, with it 742
        hknpSimulationThreadContext* threadContext = simulationContext->getThreadContext();

        HK_TIMER_BEGIN2(*stream, "DispatchCommands", 0);

        m_eventDispatcher->beginDispatch(solverData, threadContext);
        m_internalPhysicsCommandDispatcher->beginDispatch(solverData, threadContext);

        m_simulationContext->dispatchPostCollideCommands(threadContext->m_world->m_commandDispatcher, m_eventDispatcher);

        m_internalPhysicsCommandDispatcher->endDispatch();
        m_eventDispatcher->endDispatch();

        HK_TIMER_END2(*stream);

        simulationContext->m_taskGraph = taskGraph;

        m_simulation->solve(*simulationContext, solverData);

        if (taskGraph->m_tasks.getSize() == 0)
        {
            m_postSolveTask->m_world = this;
            m_postSolveTask->m_solverData = solverData;
            taskGraph->addTask(m_postSolveTask);
            m_simulationStage = SimulationStage_64;
        }
        break;
    }
    case SimulationStage_64:
    {
        solverData = 0;
        m_simulationStage = SimulationStage_1;
        break;
    }
    default:
        break;
    }

    HK_TIMER_NAMED_END2(*stream, "Solve");
}
}   // namespace ns_hknpWorld_generateSolveTasks
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_TIMER_BEGIN2")
#pragma pop_macro("HK_TIMER_END2")
#pragma pop_macro("HK_TIMER_NAMED_END2")

// @f4 0x1414bd2b0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:2959
namespace ns_hknpWorld_stepCollide {
// src: PC_PDB_2019 0x1414bd2b0

extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream__m_instance: the thread-local monitor stream slot

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        __forceinline void setTime()
        {
            m_time0 = static_cast<unsigned int>(__rdtsc());
        }

        const char* m_commandAndMonitor;
        unsigned int m_time0;
        unsigned int m_time1;
    };

    static hkMonitorStream* getInstancePtr()
    {
        return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    __forceinline hkBool memoryAvailable()
    {
        return m_end.val() < m_capacityMinus16.val();
    }

    void timerCommand(const char* command)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end.val());
            h->m_commandAndMonitor = command;
            h->setTime();
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};
// src: Havok 2014.1.0 SDK, hkMonitorStream.h / hkMonitorStream.inl

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_unknown000[0x38];
};

class hknpWriteAccessGuard
{
public:
    hknpWriteAccessGuard(hknpThreadSafetyCheck& check) : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }

    hknpThreadSafetyCheck& m_check;
};

class hkTask : public hkReferencedObject
{
public:
    virtual void process() = 0;
};

struct hkTaskGraph
{
    struct TaskInfo
    {
        hkRefPtr<hkTask> m_task;
        int m_multiplicity;
    };

    struct TaskIdDiscriminant;
    typedef hkHandle<hkUint16, 0xffff, TaskIdDiscriminant> TaskId;

    struct Dependency
    {
        TaskId m_parentId;
        TaskId m_childId;
    };

    ~hkTaskGraph();

    const hkArray<TaskInfo, hkContainerHeapAllocator>& getTasks() const
    {
        return m_tasks;
    }

    hkArray<TaskInfo, hkContainerHeapAllocator> m_tasks;
    hkArray<Dependency, hkContainerHeapAllocator> m_dependencies;
};
// src: Havok 2014.1.0 SDK, hkTaskGraph.h / hkTask.h

struct hkTaskGraph::TaskIdDiscriminant
{
};

class hkTaskScheduler
{
public:
    enum ExecutionPolicy
    {
        EXECUTION_POLICY_DEFAULT,
        EXECUTION_POLICY_BREADTH_FIRST,
        EXECUTION_POLICY_DEPTH_FIRST
    };
};

class hkTaskQueue
{
public:
    struct GraphIdDiscriminant;
    typedef hkHandle<unsigned char, 255, GraphIdDiscriminant> GraphId;

    enum WaitingMode
    {
        WAIT_UNTIL_ALL_TASKS_FINISHED,
        WAIT_UNTIL_NO_TASKS_REMAIN,
        WAIT_UNTIL_QUEUE_CLOSED,
        DONT_WAIT
    };

    GraphId addGraph(const hkTaskGraph* taskGraph, unsigned char leastNumTasksToRunOnMainThread, hkTaskScheduler::ExecutionPolicy executionPolicy);
    void processGraph(GraphId graphId, WaitingMode waitingMode);
    void removeGraph(GraphId graphId);
};

struct hkTaskQueue::GraphIdDiscriminant
{
};

class hknpSolverData;

class hknpWorld
{
public:
    void stepCollide(const hknpStepInput& stepInput, hkTaskQueue* taskQueue, hknpSolverData*& solverDataOut);
    void generateCollideTasks(const hknpStepInput& stepInput, hkTaskGraph* taskGraph, hknpSolverData*& solverDataOut);

    unsigned char m_unknown000[0x690];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

void hknpWorld::stepCollide(const hknpStepInput& stepInput, hkTaskQueue* taskQueue, hknpSolverData*& solverDataOut)
{
    hknpWriteAccessGuard access(m_threadSafetyCheck);

    hkMonitorStream* monitorStream = hkMonitorStream::getInstancePtr();   // Q14: the thread monitor stream, kept for the bytes (the PDB lists no such local); 571 B with it (exact), 684 B without
    monitorStream->timerCommand("TtPhysics");

    solverDataOut = 0;

    for (;;)
    {
        hkTaskGraph taskGraph;
        generateCollideTasks(stepInput, &taskGraph, solverDataOut);

        if (taskGraph.getTasks().getSize() == 0)
        {
            break;
        }

        if (taskGraph.getTasks().getSize() == 1 && taskGraph.getTasks()[0].m_multiplicity == 1)
        {
            const hkTaskGraph::TaskInfo& task = taskGraph.getTasks()[0];   // Q14: the single task entry, kept for the bytes (the PDB lists no such local); 571 B with it, 575 B without
            monitorStream->timerCommand("TtCollide");
            task.m_task->process();
            monitorStream->timerCommand("Et");
        }
        else
        {
            hkTaskQueue::GraphId graphId = taskQueue->addGraph(&taskGraph, 0, hkTaskScheduler::EXECUTION_POLICY_DEFAULT);
            monitorStream->timerCommand("TtCollide");
            taskQueue->processGraph(graphId, hkTaskQueue::WAIT_UNTIL_ALL_TASKS_FINISHED);
            monitorStream->timerCommand("Et");
            taskQueue->removeGraph(graphId);
        }
    }

    monitorStream->timerCommand("EtPhysics");
}
}   // namespace ns_hknpWorld_stepCollide

// @f4 0x1414bd500  Havok/physics/physics/dynamics/world/hknpWorld.cpp:3201
namespace ns_hknpWorld_stepSolve {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" unsigned __int64 __rdtsc(void);

extern unsigned long hkMonitorStream_m_instance;

class hkTaskQueue;
class hknpSolverData;
class hknpWorld;
struct hknpThreadSafetyCheck {
    char m_pad[8];
};

struct hkMonitorStream {
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    struct TimerCommand {
        const char* m_commandAndMonitor;
        unsigned m_time0;
    };
    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }
    bool memoryAvailable() { return m_end < m_capacityMinus16; }
    void timer(const char* name)
    {
        if (memoryAvailable()) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            h->m_commandAndMonitor = name;
            h->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
};

struct hkTask {
    virtual ~hkTask();
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void process();
};

struct TaskInfo {
    hkTask* m_task;
    int m_numDependencies;
};

struct hkTaskGraph {
    hkTaskGraph()
        : m_nodes(0), m_numNodes(0), m_nodesCapacityAndFlags(0x80000000), m_deps(0), m_numDeps(0), m_depsCapacityAndFlags(0x80000000)
    {
    }
    ~hkTaskGraph();
    TaskInfo* m_nodes;
    int m_numNodes;
    int m_nodesCapacityAndFlags;
    void* m_deps;
    int m_numDeps;
    int m_depsCapacityAndFlags;
};

struct hkTaskGraphId {
    unsigned char m_value;
};

extern void hknpThreadSafetyCheck_acquireWriteAccess(hknpThreadSafetyCheck* self);
extern void hknpWorld_generateSolveTasks(hknpWorld* self, hknpSolverData*& solverData, hkTaskGraph* taskGraph);
extern void hkTaskQueue_addGraph(hkTaskQueue* self, hkTaskGraphId* result, const hkTaskGraph* taskGraph, unsigned char priority, int executionPolicy);
extern void hkTaskQueue_processGraph(hkTaskQueue* self, hkTaskGraphId graphId, int waitingMode);
extern void hkTaskQueue_removeGraph(hkTaskQueue* self, hkTaskGraphId graphId);
extern void hknpThreadSafetyCheck_releaseWriteAccess(hknpThreadSafetyCheck* self);

struct hknpWriteGuard {
    hknpWriteGuard(hknpThreadSafetyCheck* c) : m_check(c) { hknpThreadSafetyCheck_acquireWriteAccess(c); }
    ~hknpWriteGuard() { hknpThreadSafetyCheck_releaseWriteAccess(m_check); }
    hknpThreadSafetyCheck* m_check;
};

class hknpWorld {
public:
    void stepSolve(hknpSolverData*& solverData, hkTaskQueue* taskQueue);
    char m_pad[0x690];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x1414bd500
void hknpWorld::stepSolve(hknpSolverData*& solverData, hkTaskQueue* taskQueue)
{
    hknpWriteGuard guard(&m_threadSafetyCheck);
    hkMonitorStream& stream = hkMonitorStream::getInstance();
    stream.timer("TtPhysics");

    for (;;) {
        hkTaskGraph taskGraph;
        hknpWorld_generateSolveTasks(this, solverData, &taskGraph);
        if (taskGraph.m_numNodes == 0)
            break;
        int numNodes = taskGraph.m_numNodes;
        if (numNodes == 1 && taskGraph.m_nodes->m_numDependencies == numNodes) {
            TaskInfo* node = taskGraph.m_nodes;
            stream.timer("TtSolve");
            node->m_task->process();
            stream.timer("Et");
        } else {
            hkTaskGraphId graphId;
            hkTaskQueue_addGraph(taskQueue, &graphId, &taskGraph, 0, 0);
            stream.timer("TtSolve");
            hkTaskQueue_processGraph(taskQueue, graphId, 0);
            stream.timer("Et");
            hkTaskQueue_removeGraph(taskQueue, graphId);
        }
    }
    stream.timer("EtPhysics");
}
}   // namespace ns_hknpWorld_stepSolve

// @f4 0x1414bd740  Havok/physics/physics/dynamics/world/hknpWorld.cpp:1502
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpWorld_reserveBodyId {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x1414bd740 (symbol map: hknpWorld::reserveBodyId(), hknpThreadSafetyCheck::acquire/release
//      Read/WriteAccess, hknpBodyManager::freeDestroyedBodyIds and allocateBody, hkSignal2<hknpWorld*,
//      hknpBodyManager*>::fire for the world's body-buffer-full signal)

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;

struct hknpBodyId : public hknpBodyIdBase
{
    hknpBodyId() {}
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    uint8_t unk00[0x10];
};

class hknpBodyManager
{
public:
    int freeDestroyedBodyIds();
    hknpBodyId allocateBody();

    uint8_t unk00[0x24];
    hknpBodyId m_firstFreeBodyId;   // 24
};

// Holds read access to a world for its lifetime.
class hknpReadAccess
{
public:
    hknpReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~hknpReadAccess() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

// Holds write access to a world for its lifetime.
class hknpWriteAccess
{
public:
    hknpWriteAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
    ~hknpWriteAccess() { m_check.releaseWriteAccess(); }

    hknpThreadSafetyCheck& m_check;
};

template <typename P0, typename P1>
class hkSignal2
{
public:
    void fire(P0 p0, P1 p1);

    void* m_slots;
};

class hknpWorld
{
public:
    hknpBodyId reserveBodyId();

    const hknpBodyManager* getBodyManager() const
    {
        hknpReadAccess access(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return &m_bodyManager;
    }

    uint8_t unk000[0x10];
    hknpBodyManager m_bodyManager;                                  // 10
    uint8_t unk038[0x4c0 - 0x38];
    hkSignal2<hknpWorld*, hknpBodyManager*> m_bodyBufferFullSignal; // 4c0
    uint8_t unk4c8[0x690 - 0x4c8];
    hknpThreadSafetyCheck m_threadSafetyCheck;                      // 690
};

hknpBodyId hknpWorld::reserveBodyId()
{
    hknpWriteAccess access(m_threadSafetyCheck);

    if (!getBodyManager()->m_firstFreeBodyId.isValid()) {
        // No free body left: free the destroyed ones, and tell the listeners when that did not help
        if (m_bodyManager.freeDestroyedBodyIds() == 0) {
            m_bodyBufferFullSignal.fire(this, &m_bodyManager);
            m_bodyManager.freeDestroyedBodyIds();
        }
    }

    return m_bodyManager.allocateBody();
}
}   // namespace ns_hknpWorld_reserveBodyId
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414bd9d0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:1523
namespace ns_hknpWorld_createBody {
struct hknpBodyIdBaseDiscriminant;
// src: PDB 1.10.155 (base class, the default constructor)
struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
};

struct hknpMotionIdBaseDiscriminant;
// src: PDB 1.10.155 (base class, the default constructor)
struct hknpMotionId : hkHandle<unsigned int, 0x7fffffff, hknpMotionIdBaseDiscriminant>
{
    hknpMotionId() {}
};

class hknpShapeSignals;
// src: PDB 1.10.155 (base class, the virtual slots in slot order up to the mutation-signal getter)
class hknpShape : public hkReferencedObject
{
public:
    virtual ~hknpShape() {}
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual hknpShapeSignals* getMutationSignals() const;
};

// src: PDB 1.10.155 (base class)
struct hknpCollisionFlags : hkFlags<void, int>
{
};

// src: PDB 1.10.155 (the size, 0x90; the static-motion sync)
class hknpBody
{
public:
    enum SpuFlagsEnum { SPU_FLAG_0 = 0 };
    unsigned char unk_0000_0090[0x90];

    void syncStaticMotionToBodyTransform();
};

// src: PDB 1.10.155 (members at their offsets; the size, 0x60)
class hkLocalFrame;
struct hknpBodyCinfo
{
    const hknpShape* m_shape;
    hknpBodyId m_reservedBodyId;
    hknpMotionId m_motionId;
    unsigned short m_qualityId;
    unsigned short m_materialId;
    unsigned int m_collisionFilterInfo;
    hknpCollisionFlags m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    unsigned __int64 m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkFlags<hknpBody::SpuFlagsEnum, unsigned char> m_spuFlags;
    unsigned char unk_0051_0058[7];
    hkLocalFrame* m_localFrame;
};

// src: PDB 1.10.155 (acquire and release of the read and write access; the size, 0x38)
class hknpThreadSafetyCheck
{
    unsigned int m_state;
    unsigned char unk_0004_0008[4];
    unsigned char unk_0008_0030[0x28];
    hkBool m_enabled;
    unsigned char unk_0031_0038[7];
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    template <int ACCESS>
    struct Accessor;
};

// src: PDB 1.10.155 (the scoped accessor, access one is the write access, and its reference member)
template <>
struct hknpThreadSafetyCheck::Accessor<1>
{
    Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireWriteAccess(); }
    ~Accessor() { m_owner.releaseWriteAccess(); }

    hknpThreadSafetyCheck& m_owner;
};

// src: PDB 1.10.155 (the scoped accessor, access zero is the read access, and its reference member)
template <>
struct hknpThreadSafetyCheck::Accessor<0>
{
    Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
    ~Accessor() { m_owner.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_owner;
};

class hknpWorld;
class hknpMotionManager;
// src: PDB 1.10.155 (members m_world, m_motionManager, m_bodies and m_firstFreeBodyId and the methods used; the size, 0xc8)
class hknpBodyManager
{
public:
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    unsigned char unk_0021_0024[3];
    hknpBodyId m_firstFreeBodyId;
    unsigned char unk_0028_00c8[0xa0];

    int freeDestroyedBodyIds();
    hknpBodyId allocateBody();
    void initializeStaticBody(hknpBody* __restrict body, hknpBodyId bodyId, const hknpBodyCinfo& cInfo);
    void initializeDynamicBody(hknpBody* __restrict body, hknpBodyId bodyId, const hknpBodyCinfo& cInfo);
};

// src: PDB 1.10.155 (registerBodyWithMutableShape; the size, 0x28)
class hknpShapeManager
{
    unsigned char unk_0000_0028[0x28];
public:
    void registerBodyWithMutableShape(hknpBody& body);
};

// src: Havok 2014.1.0 SDK, hkPtrAndInt.h / hkPtrAndInt.inl, hkSignalSlots.h / hkSignalSlots.hxx
template <class PTYPE>
class hkPtrAndInt
{
    unsigned __int64 m_ptrAndInt;
public:
    PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~unsigned __int64(0x3)); }
    unsigned int getInt() const { return (unsigned int)m_ptrAndInt & 0x3u; }
    void setPtr(PTYPE* p) { m_ptrAndInt = reinterpret_cast<unsigned __int64>(p) | getInt(); }
    void setInt(unsigned int p) { m_ptrAndInt = reinterpret_cast<unsigned __int64>(getPtr()) | p; }
};

// src: Havok 2014.1.0 SDK, hkSignalSlots.h (the slot base: its next link and its subscription test)
struct hkSlot
{
    virtual ~hkSlot() {}
    virtual hkBool32 matchMethod(const void* methodData, int methodLength) const = 0;
    hkBool32 hasNoSubscription() const { return (hkBool32)m_next.getInt(); }
    hkSlot* getNext() const { return m_next.getPtr(); }

    mutable hkPtrAndInt<hkSlot> m_next;
    void* m_object;
};

// src: Havok 2014.1.0 SDK, hkSignalSlots.h (the signal base: its slot list)
struct hkSignal
{
    hkSlot* getSlots() const { return m_slots.getPtr(); }

    mutable hkPtrAndInt<hkSlot> m_slots;
};

// src: Havok 2014.1.0 SDK, hkSignalSlots.h (the two-argument signal and its slot)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual void call(P0 p0, P1 p1) = 0;
    };
    void fire(P0 p0, P1 p1);
};

// src: Havok 2014.1.0 SDK, hkSignalSlots.h (the three-argument signal, its slot and the firing walk)
template <typename P0, typename P1, typename P2>
struct hkSignal3 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual void call(P0 p0, P1 p1, P2 p2) = 0;
    };
    void fire(P0 p0, P1 p1, P2 p2);

    __forceinline void _fire(P0 p0, P1 p1, P2 p2)
    {
        m_slots.setInt(1);

        hkPtrAndInt<hkSlot>* pPrevLink = &m_slots;
        for (hkSlot* pSlot = getSlots(); pSlot;)
        {
            hkSlot* pNextSlot = pSlot->getNext();
            if (pSlot->hasNoSubscription())
            {
                delete pSlot;
                pPrevLink->setPtr(pNextSlot);
            }
            else
            {
                ((Slot*)pSlot)->call(p0, p1, p2);

                if (pSlot->hasNoSubscription())
                {
                    delete pSlot;
                    pPrevLink->setPtr(pNextSlot);
                }
                else
                {
                    pPrevLink = &pSlot->m_next;
                }
            }
            pSlot = pNextSlot;
        }

        m_slots.setInt(0);
    }
};

// src: PDB 1.10.155 (the buffer-full signal at 0x10 and the body-created signal at 0x20; the other signals stand as gaps)
struct hknpWorldSignals
{
    unsigned char unk_0000_0010[0x10];
    hkSignal2<hknpWorld*, hknpBodyManager*> m_bodyBufferFull;
    unsigned char unk_0018_0020[8];
    hkSignal3<hknpWorld*, const hknpBodyCinfo*, hknpBodyId> m_bodyCreated;
};

// src: PDB 1.10.155 (members at their offsets, createBody and the callees used; the size, 0x6d0)
class hknpWorld
{
    unsigned char unk_0000_0010[0x10];
public:
    enum AdditionMode
    {
        DO_NOT_ADD_BODY = 0,
        ADD_BODY_NOW = 1,
        ADD_BODY_IN_NEXT_STEP = 2
    };
    enum AdditionFlagsEnum
    {
        NO_FLAGS = 0,
        START_INACTIVE = 1
    };

    hknpBodyManager m_bodyManager;
    unsigned char unk_00d8_04b0[0x3d8];
    hknpWorldSignals m_signals;
    unsigned char unk_04d8_0610[0x138];
    hknpShapeManager m_shapeManager;
    unsigned char unk_0638_0690[0x58];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    hknpBodyId createBody(const hknpBodyCinfo& bodyCinfo, AdditionMode additionMode, hkFlags<AdditionFlagsEnum, unsigned char> additionFlags);
    void addBodies(const hknpBodyId* ids, int numIds, AdditionMode additionMode, hkFlags<AdditionFlagsEnum, unsigned char> additionFlags);

protected:
    void addBodyToMotion(hknpBodyId bodyId, hknpMotionId motionId, const hkQuaternionf* worldQbody);
};

// src: PC_PDB_2019 0x1414bd9d0
hknpBodyId hknpWorld::createBody(const hknpBodyCinfo& bodyCinfo, AdditionMode additionMode, hkFlags<AdditionFlagsEnum, unsigned char> additionFlags)
{
    hknpThreadSafetyCheck::Accessor<1> writeAccess(m_threadSafetyCheck); // Q14: scoped write access, kept for the bytes (the PDB lists no such local); with it and the read-access guard below 495 B (exact), with both as direct calls 491 B (either alone as a direct call is identical)
    {
        hknpThreadSafetyCheck::Accessor<0> readAccess(m_threadSafetyCheck); // Q14: scoped read access, kept for the bytes (the PDB lists no such local); the pair measured on the write-access line: 495 B with both guards (exact), 491 B with both as direct calls
    }

    hknpBodyId bodyId;
    if (!bodyCinfo.m_reservedBodyId.isValid())
    {
        if (!m_bodyManager.m_firstFreeBodyId.isValid())
        {
            if (m_bodyManager.freeDestroyedBodyIds() == 0)
            {
                m_signals.m_bodyBufferFull.fire(this, &m_bodyManager);
                m_bodyManager.freeDestroyedBodyIds();
            }
        }
        hknpBodyId allocatedBodyId = m_bodyManager.allocateBody(); // Q14: the newly allocated body id, kept for the bytes (the PDB lists no such local); 495 B with it (exact), 511 B without
        bodyId = allocatedBodyId;
    }
    else
    {
        bodyId = bodyCinfo.m_reservedBodyId;
    }

    hknpBody* body = &m_bodyManager.m_bodies[(int)bodyId.valueUnchecked()];
    if (bodyCinfo.m_motionId.valueUnchecked() == 0)
    {
        m_bodyManager.initializeStaticBody(body, bodyId, bodyCinfo);
        body->syncStaticMotionToBodyTransform();
    }
    else
    {
        m_bodyManager.initializeDynamicBody(body, bodyId, bodyCinfo);
        addBodyToMotion(bodyId, bodyCinfo.m_motionId, &bodyCinfo.m_orientation);
    }

    m_signals.m_bodyCreated._fire(this, &bodyCinfo, bodyId);

    if (additionMode)
        addBodies(&bodyId, 1, additionMode, additionFlags);

    if (bodyCinfo.m_shape->getMutationSignals() && !bodyCinfo.m_flags.anyIsSet(0x80000))
        m_shapeManager.registerBodyWithMutableShape(*body);

    return bodyId;
}
}   // namespace ns_hknpWorld_createBody

// @f4 0x1414be430  Havok/physics/physics/dynamics/world/hknpWorld.cpp:1481
namespace ns_hknpWorld_commitAddBodies {
// src: PC_PDB_2019 0x1414be430

struct hknpBodyId { unsigned int m_serialAndIndex; };

class hknpThreadSafetyCheck
{
public:
	void acquireWriteAccess();
	void releaseWriteAccess();
	void acquireReadAccess();
	void releaseReadAccess();
};

class hknpMotionManager;
class hknpBody;
class hkAabb16;
class hkStringPtr;
class hknpBodyManager
{
	friend class hknpWorld;
protected:
	void clearPendingAddLists();
public:

	hknpWorld* m_world;
	hknpMotionManager* m_motionManager;
	hknpBody* m_bodies_m_data;
	void* unk18;
	void* unk20;
	hkAabb16* m_previousAabbs_m_data;
	void* unk30;
	hkStringPtr* m_bodyNames_m_data;
	void* unk40;
	void* m_propertyMap_m_elem;
	void* unk50;
	void* unk58;
	void* unk60;
	hknpBodyId* m_activeBodyIds_m_data;
	void* unk70;
	void* m_bodyIdToCellIndexMap_m_data;
	void* unk80;
	void* m_scheduledBodyChanges_m_data;
	void* unk90;
	void* m_scheduledBodyChangeIndices_m_data;
	void* unkA0;
	hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsActive;
	hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};

class hknpWorld : public hkReferencedObject
{
public:
	enum AdditionMode { START_DEACTIVATED = 0, DEFAULT_ADDITION = 1 };
	enum AdditionFlagsEnum { ACTIVATE_NEW_BODIES = 1 };
	typedef hkFlags<AdditionFlagsEnum, unsigned char> AdditionFlags;

	void addBodies(const hknpBodyId* ids, int numIds, AdditionMode mode, AdditionFlags flags);
	void commitAddBodies();

	hknpBodyManager m_bodyManager;
	hknpBodyManager* m_motionManager_m_bodyManager;
	char unkD0;
	hknpThreadSafetyCheck& GetCheck() { return *(hknpThreadSafetyCheck*)((char*)this + 0x690); }
};

struct WriteScope
{
	__forceinline WriteScope(hknpThreadSafetyCheck& c) : m_check(&c) { m_check->acquireWriteAccess(); }
	__forceinline ~WriteScope() { m_check->releaseWriteAccess(); }
	hknpThreadSafetyCheck* m_check;
};

void hknpWorld::commitAddBodies()
{
	WriteScope ws(GetCheck());
	GetCheck().acquireReadAccess();
	GetCheck().releaseReadAccess();
	if (m_bodyManager.m_bodiesToAddAsActive.getSize())
		addBodies(m_bodyManager.m_bodiesToAddAsActive.begin(), m_bodyManager.m_bodiesToAddAsActive.getSize(), DEFAULT_ADDITION, AdditionFlags(0));
	if (m_bodyManager.m_bodiesToAddAsInactive.getSize())
		addBodies(m_bodyManager.m_bodiesToAddAsInactive.begin(), m_bodyManager.m_bodiesToAddAsInactive.getSize(), DEFAULT_ADDITION, AdditionFlags(1));
	m_bodyManager.clearPendingAddLists();
}
}   // namespace ns_hknpWorld_commitAddBodies

// @f4 0x1414be4e0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:1614
namespace ns_hknpWorld_removeBodies {
extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern const char str_TtFireBodyRemoved;      // game's "TtFireBodyRemoved" monitor string (.rdata)
extern const char str_Et;      // game's trailing monitor payload object (.rdata)


struct hknpBodyId
{
    unsigned int m_serialAndIndex;
};

struct hknpMotionId
{
    unsigned int m_serialAndIndex;
};

namespace hknpActivationMode
{
    enum Enum
    {
        KEEP_DEACTIVATED = 0,
        ACTIVATE = 1
    };
}

class hknpShape;
class hknpBody
{
public:
    float m_transform[16];
    enum FlagsEnum
    {
        IS_STATIC = 0x1,
        IS_ACTIVE = 0x8
    };

    hkFlags<FlagsEnum, hkUint32> m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    hkUint32 m_broadPhaseId;
    hkUint8 m_unk70[0x20];
    hkBool32 isStatic() const { return m_flags.anyIsSet(IS_STATIC); }
    hkBool32 isActive() const { return m_flags.anyIsSet(IS_ACTIVE); }
    bool isStaticB() const { return m_flags.anyIsSet(IS_STATIC) != 0; }
    bool isActiveB() const { return m_flags.anyIsSet(IS_ACTIVE) != 0; }
    hkBool32 isAddedToWorld() const { return m_broadPhaseId != 0xffffffff; }
    bool isAddedToWorldB() const { return m_broadPhaseId != 0xffffffff; }
    hkBool isStaticH() const { return m_flags.anyIsSet(IS_STATIC) != 0; }
    hkBool isActiveH() const { return m_flags.anyIsSet(IS_ACTIVE) != 0; }
    hkBool isStaticOrActiveH() const { return m_flags.anyIsSet(IS_STATIC | IS_ACTIVE) != 0; }
    hkBool isAddedToWorldH() const { return m_broadPhaseId != 0xffffffff; }
    hkBool32 isAddedToWorldInc() const { return m_broadPhaseId + 1; }
};

namespace hknpBSBroadPhaseConfigUtil
{
    unsigned char getBroadphaseLayerAsActive(const hknpBody& body);
}

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    hkUint64 m_unk00;
};

class hknpDeactivationManager
{
public:
    void markBodyForActivation(hknpBodyId bodyId);
};

class hknpBroadPhase
{
public:
    virtual ~hknpBroadPhase();
    virtual void addBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies);
    virtual void removeBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies);
};

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

class hkSlot
{
public:
    virtual ~hkSlot();
    virtual bool matchMethod(const void* method, int size);
    virtual void call(class hknpWorld* world, hknpBodyId bodyId);

    hkUlong m_next;
};

struct hknpScheduledBodyChange
{
    hknpBodyId m_bodyId;
    hkFlags<int, hkUint16> m_scheduledBodyFlags;
    hkUint16 m_unk06;
    int m_pendingAddIndex;
};

class hknpWorld
{
public:
    void removeBodies(const hknpBodyId* bodyIds, int numBodies, hknpActivationMode::Enum activationMode);
    void activateBodiesInAabb(const hkAabb16& aabb, unsigned int collisionFilterInfo, unsigned char broadPhaseLayer);

protected:
    void unregisterBodyAtActiveList(hknpBody* body);

public:
    hkUint64 m_unk00[4];
    hkArray<hknpBody> m_bodies;                                    // m_bodyManager.m_bodies
    hkUint8 m_unk30[0x68];
    hkArray<hknpScheduledBodyChange> m_scheduledBodyChanges;      // m_bodyManager
    hkArray<int> m_scheduledBodyChangeIndices;                     // m_bodyManager
    hkArray<hknpBodyId> m_bodiesToAddAsActive;                     // m_bodyManager
    hkArray<hknpBodyId> m_bodiesToAddAsInactive;                   // m_bodyManager
    hkUint8 m_unkd8[0xa0];
    hknpBroadPhase* m_broadPhase;
    hkUint8 m_unk180[0x318];
    hkUint8 m_deactivationEnabled;
    hknpDeactivationManager* m_deactivationManager;
    hkUint8 m_unk4a8[0x38];
    hkUlong m_bodyRemovedSlots;                                        // m_signals.m_bodyRemoved
    hkUint8 m_unk4e8[0x1a8];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpWorldEx : public hknpWorld
{
public:
    void removeActiveMotionIfNoAddedBodies(hknpMotionId motionId);
};

// src: PC_PDB_2019 0x1414be4e0
void hknpWorld::removeBodies(const hknpBodyId* bodyIds, int numBodies, hknpActivationMode::Enum activationMode)
{
    struct WriteGuard {
        hknpThreadSafetyCheck* check;
        WriteGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireWriteAccess(); check->acquireReadAccess(); check->releaseReadAccess(); check->acquireReadAccess(); check->releaseReadAccess(); }
        ~WriteGuard() { check->acquireReadAccess(); check->releaseReadAccess(); check->releaseWriteAccess(); }
    };
    WriteGuard guard(&m_threadSafetyCheck);

    int numRemovedFromBroadPhase = 0;
    for (int i = 0; i < numBodies; i++)
    {
        hknpBodyId bodyId = bodyIds[i];
        int changeIndex = m_scheduledBodyChangeIndices[bodyId.m_serialAndIndex];
        if (changeIndex != 0x7fffffff)
        {
            hknpScheduledBodyChange& change = m_scheduledBodyChanges[changeIndex];
            if (change.m_scheduledBodyFlags.anyIsSet(5))
            {
                hkArray<hknpBodyId>& list = change.m_scheduledBodyFlags.anyIsSet(1) ? m_bodiesToAddAsActive : m_bodiesToAddAsInactive;
                int last = list.getSize() - 1;
                int index = change.m_pendingAddIndex;
                if (index != last)
                {
                    hknpBodyId lastId = list[last];
                    m_scheduledBodyChanges[m_scheduledBodyChangeIndices[lastId.m_serialAndIndex]].m_pendingAddIndex = index;
                    list[index] = lastId;
                }
                list.popBack();
                change.m_pendingAddIndex = 0x7fffffff;
                change.m_scheduledBodyFlags.clear(5);
                continue;
            }
        }

        hknpBody& body = m_bodies[bodyId.m_serialAndIndex];
        if (!body.isAddedToWorldInc())
            continue;

        numRemovedFromBroadPhase++;

        if (m_bodyRemovedSlots & ~hkUlong(3))
        {
            hkMonitorStream& stream = *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
            if (stream.m_end < stream.m_capacityMinus16)
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
                h->m_commandAndMonitor = &str_TtFireBodyRemoved;
                h->m_time0 = hkUint32(__rdtsc());
                stream.m_end = reinterpret_cast<char*>(h + 1);
            }

            m_bodyRemovedSlots &= ~hkUlong(2);
            m_bodyRemovedSlots |= 1;
            hkUlong* prevNext = &m_bodyRemovedSlots;
            for (hkSlot* slot = reinterpret_cast<hkSlot*>(m_bodyRemovedSlots & ~hkUlong(3)); slot; )
            {
                hkSlot* next = reinterpret_cast<hkSlot*>(slot->m_next & ~hkUlong(3));
                if (hkUint32(slot->m_next) & 3)
                {
                    delete slot;
                    *prevNext = hkUlong(*prevNext & 3) | hkUlong(next);
                }
                else
                {
                    slot->call(this, bodyId);
                    if (hkUint32(slot->m_next) & 3)
                    {
                        delete slot;
                        *prevNext = hkUlong(*prevNext & 3) | hkUlong(next);
                    }
                    else
                    {
                        prevNext = &slot->m_next;
                    }
                }
                slot = next;
            }
            m_bodyRemovedSlots &= ~hkUlong(3);

            if (stream.m_end < stream.m_capacityMinus16)
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
                h->m_commandAndMonitor = &str_Et;
                h->m_time0 = hkUint32(__rdtsc());
                stream.m_end = reinterpret_cast<char*>(h + 1);
            }
        }

        hkUint32 rawFlags = body.m_flags.get(0xffffffff);
        union { hkUint32 m_all; hkUint8 m_bytes[4]; } sel;
        sel.m_all = rawFlags & 9;
        hkUint8 masked = sel.m_bytes[0];
        if (!masked)
        {
            if (m_deactivationEnabled != masked)
                m_deactivationManager->markBodyForActivation(bodyId);
        }
        else if (rawFlags & 1)
        {
            if (activationMode == hknpActivationMode::ACTIVATE)
                activateBodiesInAabb(body.m_aabb, body.m_collisionFilterInfo, hknpBSBroadPhaseConfigUtil::getBroadphaseLayerAsActive(body));
        }
        else
        {
            unregisterBodyAtActiveList(&body);
        }
    }

    if (numRemovedFromBroadPhase > 0)
        m_broadPhase->removeBodies(bodyIds, numBodies, m_bodies.begin());

    for (int i = 0; i < numBodies; i++)
    {
        hknpBody& body = m_bodies[bodyIds[i].m_serialAndIndex];
        body.m_broadPhaseId = 0xffffffff;
        hkUint32* fp = reinterpret_cast<hkUint32*>(&body.m_flags);
        hkUint32 f = *fp;
        f ^= (f & 0x40000u);
        f |= 0x400u;
        *fp = f;
        static_cast<hknpWorldEx*>(this)->removeActiveMotionIfNoAddedBodies(body.m_motionId);
    }

}
}   // namespace ns_hknpWorld_removeBodies

// @f4 0x1414be860  Havok/physics/physics/dynamics/world/hknpWorld.cpp:1714
namespace ns_hknpWorld_destroyBodies {
// Havok dynamics world (Physics2012/Dynamics/World/hknpWorld.cpp): destroying bodies
// that were created by the world.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern const char str_Et[];   // "Et"
extern const char str_TtFireBodyDestroyed[];   // "TtFireBodyDestroyed"
extern unsigned char hknpBody_s_isShapeReferenceCountingEnabled;  // hknpBody::s_isShapeReferenceCountingEnabled
extern unsigned hkMonitorStream_m_instance;       // hkMonitorStream__m_instance.m_slotID

class hknpWorld;
class hknpBody;
class hknpMotion;
class hknpShape;
class hknpShapeSignals;
class hknpShapeManager;
class hknpMotionManager;
class hknpDeactivationManager;

// src: PDB 1.10.155
struct hknpBodyId
{
	int m_value;
};

// src: PDB 1.10.155
struct hknpMotionId
{
	int m_value;
};

// src: PDB 1.10.155
struct hknpSolverIdDiscriminant;
typedef hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> hknpSolverId;

// src: PDB 1.10.155
struct hknpActivationMode
{
	enum Enum
	{
		KEEP_DEACTIVATED = 0x0,
		ACTIVATE = 0x1
	};
};

// src: PDB 1.10.155
struct hknpCollisionFlags : hkFlags<void, int>
{
	enum Enum
	{
		USER_FLAG_3 = 0x80000,
		MASK_INTERNAL_BODY_FLAGS = 0xF
	};
};

// src: PDB 1.10.155 (Common/Base/Types/hkSignalSlots.h)
class hkSlot;

// src: PDB 1.10.155
class hkPtrAndInt
{
	public:
		enum
		{
			WALK_IN_PROGRESS = 1,   // a slot list is being walked
			CHANGE_PENDING = 2      // a slot was changed during the walk
		};

		hkSlot* getPtr() const { return (hkSlot*)(m_ptrAndInt & ~(hkUlong)3); }
		hkUint32 getInt() const { return hkUint32(m_ptrAndInt) & 3; }
		void setPtr(const hkSlot* slot) { m_ptrAndInt = hkUlong(getInt()) | (hkUlong)slot; }

		hkUlong m_ptrAndInt;
};

// src: PDB 1.10.155
class hkSlot
{
	public:
		virtual ~hkSlot() {}
		virtual hkBool32 matchMethod(const void* methodData, int methodLength) const = 0;

		hkSlot* getNext() const { return m_next.getPtr(); }
		hkBool32 hasNoSubscription() const { return m_next.getInt() != 0; }

		hkPtrAndInt m_next;   // 0x08
		void* m_object;       // 0x10
};

// src: PDB 1.10.155 (Common/Base/Monitor/hkMonitorStream.h)
class hkMonitorStream
{
	public:
		struct TimerCommand
		{
			const char* m_commandAndMonitor;   // 0x00
			unsigned int m_time0;              // 0x08
			unsigned int m_time1;              // 0x0c
		};

		static hkMonitorStream* getInstance() { return (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance); }

		char* getEnd() const { return m_end; }
		char* getCapacityMinus16() const { return m_capacityMinus16; }
		void setEnd(char* end) { m_end = end; }

		char* m_start;             // 0x00
		char* m_end;               // 0x08
		char* m_capacity;          // 0x10
		char* m_capacityMinus16;   // 0x18
};

// src: PDB 1.10.155
template <typename ARG1, typename ARG2>
class hkSignal2
{
	public:
		class Slot : public hkSlot
		{
			public:
				virtual void call(ARG1 arg1, ARG2 arg2);
		};

		__forceinline void _fire(ARG1 arg1, ARG2 arg2)
		{
			if (m_slots.getPtr() == 0)
				return;

			hkMonitorStream& mStream = *hkMonitorStream::getInstance();

			if (mStream.getEnd() < mStream.getCapacityMinus16())
			{
				hkMonitorStream::TimerCommand* command = (hkMonitorStream::TimerCommand*)mStream.getEnd();
				command->m_commandAndMonitor = str_TtFireBodyDestroyed;
				command->m_time0 = (unsigned int)__rdtsc();
				mStream.setEnd((char*)&command[1]);
			}

			m_slots.m_ptrAndInt &= ~(hkUlong)hkPtrAndInt::CHANGE_PENDING;
			m_slots.m_ptrAndInt |= hkPtrAndInt::WALK_IN_PROGRESS;

			hkPtrAndInt* prev = &m_slots;
			hkSlot* slot = m_slots.getPtr();
			if (slot != 0)
			{
				do
				{
					hkSlot* next = slot->getNext();
					if (slot->hasNoSubscription())
					{
						delete slot;
						prev->setPtr(next);
					}
					else
					{
						((Slot*)slot)->call(arg1, arg2);
						if (slot->hasNoSubscription())
						{
							delete slot;
							prev->setPtr(next);
						}
						else
						{
							prev = &slot->m_next;
						}
					}
					slot = next;
				}
				while (slot != 0);
			}

			m_slots.m_ptrAndInt &= ~(hkUlong)3;

			if (mStream.getEnd() < mStream.getCapacityMinus16())
			{
				hkMonitorStream::TimerCommand* endCommand = (hkMonitorStream::TimerCommand*)mStream.getEnd();
				endCommand->m_commandAndMonitor = str_Et;
				endCommand->m_time0 = (unsigned int)__rdtsc();
				mStream.setEnd((char*)&endCommand[1]);
			}
		}

		hkPtrAndInt m_slots;
};

// src: PDB 1.10.155
class hknpShape : public hkReferencedObject
{
	public:
		virtual int getType();
		virtual int calcSize();
		virtual void calcAabb(const hkTransformf* transform, void* aabb);
		virtual hknpShapeSignals* getMutationSignals() const;
};

// src: PDB 1.10.155
class hknpBody
{
	public:
		hkTransformf m_transform;              // 0x00
		hknpCollisionFlags m_flags;            // 0x40
		unsigned int m_collisionFilterInfo;    // 0x44
		const hknpShape* m_shape;              // 0x48
		char m_unknown050[0x10];               // 0x50
		hknpBodyId m_id;                       // 0x60
		hknpBodyId m_nextAttachedBodyId;       // 0x64
		hknpMotionId m_motionId;               // 0x68
		char m_unknown06c[0x24];               // 0x6c
};

// src: PDB 1.10.155
class hknpMotion
{
	public:
		hkVector4f m_centerOfMassAndMassFactor;   // 0x00
		hkQuaternionf m_orientation;              // 0x10
		hkHalf m_inverseInertia[4];               // 0x20
		hknpBodyId m_firstAttachedBodyId;         // 0x28
		hknpSolverId m_solverId;                  // 0x2c
		char m_unknown030[0x50];                  // 0x30
};

// src: PDB 1.10.155
class hknpBodyManager
{
	public:
		enum
		{
			INVALID_BODY_INDEX = 0x7FFFFFFF
		};

		// src: PDB 1.10.155
		struct ScheduledBodyChange
		{
			enum ScheduledBodyFlagsEnum
			{
				ADD_ACTIVE = 0x1,
				ADD_INACTIVE = 0x4,
				REBUILD_MASS_PROPERTIES = 0x8,
				REMOVE = 0x10,          // src: reasoned
				MOVED_STATIC = 0x20
			};

			hknpBodyId m_bodyId;                                              // 0x00
			hkFlags<ScheduledBodyFlagsEnum, unsigned short> m_scheduledBodyFlags; // 0x04
			unsigned int m_pendingAddIndex;                                   // 0x08

			void clear();
		};

		char m_unknown000[0x10];                                                 // 0x00
		hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;                    // 0x10
		char m_unknown020[0x3c];                                                 // 0x20
		unsigned int m_numMarkedBodies;                                          // 0x5c
		char m_unknown060[0x28];                                                 // 0x60
		hkArray<ScheduledBodyChange, hkContainerHeapAllocator> m_scheduledBodyChanges;  // 0x88
		hkArray<unsigned int, hkContainerHeapAllocator> m_scheduledBodyChangeIndices;   // 0x98
		char m_unknown0a8[0x20];                                                 // 0xa8
};

// src: PDB 1.10.155
class hknpMotionManager
{
	public:
		void removeActiveMotion(hknpMotion& motion, hknpMotionId motionId);

		char m_unknown000[0x8];                                             // 0x00
		hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;            // 0x08
		char m_unknown018[0x30];                                            // 0x18
};

// src: PDB 1.10.155
class hknpShapeManager
{
	public:
		void deregisterBodyWithMutableShape(hknpBody& body);

		char m_unknown000[0x80];
};

// src: PDB 1.10.155
class hknpDeactivationManager
{
	public:
		void removeInvalidBodiesFromNewActivatedBodiesList();
};

// src: PDB 1.10.155
class hknpThreadSafetyCheck
{
	public:
		void acquireWriteAccess();
		void releaseWriteAccess();

		char m_unknown000[0x40];
};

// src: PDB 1.10.155
struct hknpWorldSignals
{
	char m_unknown000[0x38];                                        // 0x000
	hkSignal2<hknpWorld*, hknpBodyId> m_bodyDestroyed;              // 0x038
	char m_unknown040[0x120];                                       // 0x040
};

// src: PDB 1.10.155
class hknpWorld : public hkReferencedObject
{
	public:
		void destroyBodies(const hknpBodyId* bodyIds, int numBodies, hknpActivationMode::Enum activationMode);
		void removeBodies(const hknpBodyId* bodyIds, int numBodies, hknpActivationMode::Enum activationMode);

	protected:
		void removeBodyFromMotion(hknpBody* body);

	public:
		hknpBodyManager m_bodyManager;                      // 0x010
		hknpMotionManager m_motionManager;                  // 0x0d8
		char m_unknown120[0x380];                           // 0x120
		hknpDeactivationManager* m_deactivationManager;     // 0x4a0
		char m_unknown4a8[0x8];                             // 0x4a8
		hknpWorldSignals m_signals;                         // 0x4b0
		hknpShapeManager m_shapeManager;                    // 0x610
		hknpThreadSafetyCheck m_threadSafetyCheck;          // 0x690
};

// src: PC_PDB_2019 0x1414be860
class hknpWriteAccessScope
{
	public:
		__forceinline hknpWriteAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireWriteAccess(); }
		__forceinline ~hknpWriteAccessScope() { m_check->releaseWriteAccess(); }
		hknpThreadSafetyCheck* m_check;
};

void hknpWorld::destroyBodies(const hknpBodyId* bodyIds, int numBodies, hknpActivationMode::Enum activationMode)
{
	hknpWriteAccessScope accessScope(&m_threadSafetyCheck);
	removeBodies(bodyIds, numBodies, activationMode);

	for (int bodyIndex = 0; bodyIndex < numBodies; ++bodyIndex)
	{
		hknpBodyId bodyId = bodyIds[bodyIndex];
		hknpBody* body = &m_bodyManager.m_bodies[bodyId.m_value];

		// A body with a mutable shape is registered with the shape manager unless it
		// was flagged when it was registered.
		if (body->m_shape->getMutationSignals() != 0 && (body->m_flags.get() & hknpCollisionFlags::USER_FLAG_3) == 0)
		{
			m_shapeManager.deregisterBodyWithMutableShape(*body);
		}

		m_signals.m_bodyDestroyed._fire(this, bodyId);

		hknpMotionId motionId = body->m_motionId;
		if (motionId.m_value != 0)
		{
			hknpMotion* motion = &m_motionManager.m_motions[motionId.m_value];

			if (body->m_nextAttachedBodyId.m_value == bodyId.m_value && motion->m_solverId.isValid())
			{
				m_motionManager.removeActiveMotion(*motion, motionId);
			}

			removeBodyFromMotion(body);
		}

		body = &m_bodyManager.m_bodies[bodyId.m_value];
		body->m_flags.clear(hknpCollisionFlags::MASK_INTERNAL_BODY_FLAGS);

		const hknpShape* shape = body->m_shape;
		if (shape != 0 && hknpBody_s_isShapeReferenceCountingEnabled)
		{
			shape->removeReference();
		}

		unsigned int* changeIndex = &m_bodyManager.m_scheduledBodyChangeIndices[bodyId.m_value];
		hknpBodyManager::ScheduledBodyChange* change;
		if (*changeIndex != hknpBodyManager::INVALID_BODY_INDEX)
		{
			change = &m_bodyManager.m_scheduledBodyChanges[*changeIndex];
		}
		else
		{
			*changeIndex = m_bodyManager.m_scheduledBodyChanges.getSize();
			change = &m_bodyManager.m_scheduledBodyChanges.expandOne();
			change->clear();
			change->m_bodyId = bodyId;
		}

		change->m_scheduledBodyFlags.orWith(hknpBodyManager::ScheduledBodyChange::REMOVE);
		++m_bodyManager.m_numMarkedBodies;
	}

	m_deactivationManager->removeInvalidBodiesFromNewActivatedBodiesList();
}
}   // namespace ns_hknpWorld_destroyBodies

// @f4 0x1414bfea0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:1785
namespace ns_hknpWorld_destroyMotions {
struct hknpMotionId
{
    int m_value;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

struct hknpReadAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpReadAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpReadAccessGuard()
    {
        m_check.releaseReadAccess();
    }
};

class hknpBodyManager
{
public:
    unsigned char m_padding00_c8[0xc8];
};

class hknpMotionManager
{
public:
    unsigned char m_padding00_08[0x08];
    void markMotionForDeletion(hknpMotionId motionId);
};

class hknpWorld
{
public:
    unsigned char m_base[0x10];
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    unsigned char m_mid[0x508 - 0x10 - sizeof(hknpBodyManager) - sizeof(hknpMotionManager)];
    hkSignal2<hknpWorld*, hknpMotionId> m_motionDestroyedSignal;
    unsigned char m_mid2[0x690 - 0x508 - sizeof(hkSignal2<hknpWorld*, hknpMotionId>)];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void destroyMotions(hknpMotionId* ids, int numIds);
};

// src: PC_PDB_2019 0x1414bfea0
void hknpWorld::destroyMotions(hknpMotionId* ids, int numIds)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    {
        hknpReadAccessGuard readGuard(m_threadSafetyCheck);
    }
    for (int i = 0; i < numIds; ++i)
    {
        hknpMotionId motionId = ids[i];
        m_motionDestroyedSignal.fire(this, motionId);
        m_motionManager.markMotionForDeletion(motionId);
    }
}
}   // namespace ns_hknpWorld_destroyMotions

// @f4 0x1414c0390  Havok/physics/physics/dynamics/world/hknpWorld.cpp:1185
namespace ns_hknpWorld_createConstraint {
// Havok 2014.1 types, as far as this function needs them.  src: reasoned layouts (offsets from the game's code)

// hkError::messageAssert (PC_PDB_2019 0x1416ddfb0; the symbol map has no name for it, so it is called by its address name)
int hkError_messageWarning(int id, const char* description, const char* file, int line);

struct hknpConstraintIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

// Holds write access to a physics world for its scope.  src: reasoned (the write counterpart of the verified
// hknpReadAccessScope in calcAerodynamics 0x141f957f0; with acquire/release written by hand the access pointer is not
// given the game's rbx and every other register moves)
class hknpWriteAccessScope
{
public:
    explicit hknpWriteAccessScope(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireWriteAccess(); }
    ~hknpWriteAccessScope() { rCheck.releaseWriteAccess(); }

private:
    hknpThreadSafetyCheck& rCheck;
};

class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType
    {
        CONSTRAINT_TYPE_POINTTOPATH = 3   // src: reasoned name (the type hknp does not support)
    };

    virtual int getType() const;   // slot 4 (+0x20)
};

class hknpConstraintCinfo
{
public:
    hkpConstraintData* m_constraintData;   // 0x00
    hknpBodyId m_bodyA;                    // 0x08
    hknpBodyId m_bodyB;                    // 0x0c
};

class hknpConstraint
{
public:
    enum FlagsEnum
    {
        IS_DISABLED = 4   // src: reasoned name
    };

    void init(const hknpConstraintCinfo& cinfo, hknpConstraintId id);

    hkUint8 m_pad00[0x16];
    hkUint8 m_flags;            // 0x16
    hkUint8 m_pad17[0x38 - 0x17];
};

class hknpConstraintManager
{
public:
    hknpConstraintId allocateConstraint();
    int freeDestroyedConstraintIds();

    void* m_unk00;                          // 0x00
    hkArray<hknpConstraint> m_constraints;  // 0x08
    hkUint32 m_unk18;                       // 0x18
    hknpConstraintId m_firstFreeConstraintId;   // 0x1c  src: reasoned name
};

class hknpWorld;

template <class P0, class P1>
class hkSignal2
{
public:
    void fire(P0 p0, P1 p1);

    void* m_slots;
    void* m_unk08;
};

template <class P0, class P1, class P2>
class hkSignal3
{
public:
    void fire(P0 p0, P1 p1, P2 p2);

    void* m_slots;
    void* m_unk08;
};

struct hknpActivationMode
{
    enum Enum
    {
        ACTIVATE = 0   // src: reasoned name
    };
};

class hknpWorld
{
public:
    hknpConstraintId createConstraint(const hknpConstraintCinfo& constraintCinfo);

    hkUint8 m_pad000[0x120];
    hknpConstraintManager m_constraintManager;                                      // 0x120
    hkUint8 m_pad140[0x540 - 0x140];
    hkSignal2<hknpWorld*, hknpConstraintManager*> m_constraintBufferFullSignal;      // 0x540
    hkSignal3<hknpWorld*, const hknpConstraintCinfo*, hknpConstraintId> m_constraintAddedSignal;   // 0x550
    hkSignal2<hknpWorld*, hknpConstraintId> m_constraintEnabledSignal;              // 0x560
    hkUint8 m_pad570[0x690 - 0x570];
    hknpThreadSafetyCheck m_threadSafetyCheck;                                      // 0x690
};

class hknpWorldEx : public hknpWorld
{
public:
    void handleConstraintActivationMode(hknpConstraint* constraint, hknpActivationMode::Enum mode);
};

// src: PC_PDB_2019 0x1414c0390
hknpConstraintId hknpWorld::createConstraint(const hknpConstraintCinfo& constraintCinfo)
{
    hknpWriteAccessScope writeAccess(m_threadSafetyCheck);
    m_threadSafetyCheck.acquireReadAccess();
    m_threadSafetyCheck.releaseReadAccess();

    if (!m_constraintManager.m_firstFreeConstraintId.isValid() && !m_constraintManager.freeDestroyedConstraintIds())
    {
        m_constraintBufferFullSignal.fire(this, &m_constraintManager);
        m_constraintManager.freeDestroyedConstraintIds();
    }

    hknpConstraintId constraintId = m_constraintManager.allocateConstraint();
    // Q14: the id indexes the buffer unsigned (zero-extended); hkArray::operator[](int) would sign-extend it
    hknpConstraint* constraint = m_constraintManager.m_constraints.begin() + constraintId.value();
    constraint->init(constraintCinfo, constraintId);
    m_constraintAddedSignal.fire(this, &constraintCinfo, constraintId);

    if (!(constraint->m_flags & hknpConstraint::IS_DISABLED))
    {
        if (constraintCinfo.m_constraintData->getType() == hkpConstraintData::CONSTRAINT_TYPE_POINTTOPATH)
        {
            // Q14: the warning in its own block, as Havok's warning macros expand: the stream is destroyed before the
            // flag is set, so this branch and the next end in the same flag store, which the compiler shares
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, 512);
                ostr << "Unsupported constraint type. Disabling the constraint.";
                hkError_messageWarning(0xa32e5834, assertBuf, "Dynamics\\World\\hknpWorld.cpp", 1215);
            }
            constraint->m_flags |= hknpConstraint::IS_DISABLED;
        }
        else if (constraintCinfo.m_bodyA == constraintCinfo.m_bodyB)
        {
            constraint->m_flags |= hknpConstraint::IS_DISABLED;
        }
        else
        {
            static_cast<hknpWorldEx*>(this)->handleConstraintActivationMode(constraint, hknpActivationMode::ACTIVATE);
            m_constraintEnabledSignal.fire(this, constraintId);
        }
    }

    return constraintId;
}
}   // namespace ns_hknpWorld_createConstraint

// @f4 0x1414c0520  Havok/physics/physics/dynamics/world/hknpWorld.cpp:1237
namespace ns_hknpWorld_destroyConstraints {
struct hknpBodyId
{
    int m_value;
};

template <typename T, T INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    T m_value;
};

typedef hkHandle<unsigned int, 0x7fffffffu, hknpConstraintIdDiscriminant> hknpConstraintId;

class hknpConstraint
{
public:
    ~hknpConstraint();

    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
    unsigned char m_padding08_16[0x16 - 0x08];
    unsigned char m_flags;
    unsigned char m_padding17_38[0x38 - 0x17];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

struct hknpReadAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpReadAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpReadAccessGuard()
    {
        m_check.releaseReadAccess();
    }
};

class hknpWorld;

class hknpConstraintManager
{
public:
    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;
    unsigned int m_capacity;
    unsigned int m_constraintBufferIsUserOwned;
    hknpConstraintId m_firstDestroyedConstraintId;
    hknpConstraintId m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    hknpConstraintId m_peakConstraintId;
};

void hknpConstraint_scalar_deleting_dtor(hknpConstraint* constraint, unsigned int flags);

class hknpWorld
{
public:
    unsigned char m_base[0x10];
    unsigned char m_mid[0x120 - 0x10];
    hknpConstraintManager m_constraintManager;
    unsigned char m_mid2[0x558 - 0x150];
    hkSignal2<hknpWorld*, hknpConstraintId> m_constraintRemovedSignal;
    unsigned char m_mid3[0x568 - 0x558 - sizeof(hkSignal2<hknpWorld*, hknpConstraintId>)];
    hkSignal2<hknpWorld*, hknpConstraintId> m_constraintDestroyedSignal;
    unsigned char m_mid4[0x690 - 0x568 - sizeof(hkSignal2<hknpWorld*, hknpConstraintId>)];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void destroyConstraints(const hknpConstraintId* constraintIds, int numIds);
};

// src: PC_PDB_2019 0x1414c0520
void hknpWorld::destroyConstraints(const hknpConstraintId* constraintIds, int numIds)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    {
        hknpReadAccessGuard readGuard(m_threadSafetyCheck);
    }
    for (int i = 0; i < numIds; ++i)
    {
        hknpConstraintId constraintId = constraintIds[i];
        if ((~(m_constraintManager.m_constraintBuffer[constraintId.m_value].m_flags >> 2)) & 1)
            m_constraintDestroyedSignal.fire(this, constraintId);
        m_constraintRemovedSignal.fire(this, constraintId);
        hknpConstraint* constraint = &m_constraintManager.m_constraintBuffer[constraintId.m_value];
        hknpConstraint_scalar_deleting_dtor(constraint, 0);
        constraint->m_bodyIdA.m_value = 0x7fffffff;
        hknpConstraintId* firstDestroyed = &m_constraintManager.m_firstDestroyedConstraintId;
        constraint->m_bodyIdB.m_value = firstDestroyed->m_value;
        *firstDestroyed = constraintId;
        ++m_constraintManager.m_numDestroyedConstraints;
        --m_constraintManager.m_numAllocatedConstraints;
    }
}
}   // namespace ns_hknpWorld_destroyConstraints

// @f4 0x1414c08d0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:2027
namespace ns_hknpWorld_activateBody {
// src: PC_PDB_2019 0x1414c08d0  hknpWorld::activateBody (Havok 2014.1, hknpWorld.cpp)

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
    __forceinline int value() const { return (int)m_serialAndIndex; }
};

class hknpBody
{
public:
    hkUint8 m_pad0[0x6c];
    hkUint32 m_deactivatedIslandIndex;
    hkUint8 m_pad1[0x90 - 0x70];
};

class hknpDeactivationManager
{
public:
    void markBodyForActivation(hknpBodyId bodyId);
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
    hkUint8 m_state[0x10];
};

struct hknpReadScope
{
    __forceinline hknpReadScope(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

struct hknpWriteScope
{
    __forceinline hknpWriteScope(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireWriteAccess(); }
    __forceinline ~hknpWriteScope() { m_check->releaseWriteAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBodyManager
{
public:
    hkUint8 m_pad0[0x10];
    __forceinline const hknpBody& getBody(hknpBodyId id) const { return m_bodies[id.value()]; }
    hknpBody* m_bodies;
};

class hknpWorld
{
public:
    void activateBody(hknpBodyId bodyId);

    __forceinline bool isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadScope scope(m_threadSafetyCheck);
        return true;
    }

    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpReadScope scope(m_threadSafetyCheck);
        return m_bodyManager.getBody(bodyId);
    }

    hkUint8 m_pad0[0x10];
    hknpBodyManager m_bodyManager;
    hkUint8 m_pad1[0x4a0 - 0x10 - sizeof(hknpBodyManager)];
    hknpDeactivationManager* m_deactivationManager;
    hkUint8 m_pad2[0x690 - 0x4a8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

void hknpWorld::activateBody(hknpBodyId bodyId)
{
    hknpWriteScope scope(m_threadSafetyCheck);
    isBodyValid(bodyId);
    const hknpBody& body = getBody(bodyId);
    if (body.m_deactivatedIslandIndex + 1 != 0)
    {
        m_deactivationManager->markBodyForActivation(bodyId);
    }
}
}   // namespace ns_hknpWorld_activateBody

// @f4 0x1414c0960  Havok/physics/physics/dynamics/world/hknpWorld.cpp:1956
namespace ns_hknpWorld_activateBodiesInAabb_hkAabb {
// src: PC_PDB_2019 0x1414c0960
// void hknpWorld::activateBodiesInAabb(const hkAabb& aabb) (Havok/Physics/Physics/Dynamics/World/hknpWorld.cpp):
// converts the AABB into the world's 16-bit integer space and activates the bodies overlapping it.

// hkIntVector::setConvertF32toS32's 2^31 constant ("two31").
extern const hkQuadFloat32 hkIntVector_setConvertF32toS32_two31;

// The upper bound of the 16-bit integer space (32767.0f in every lane).
extern const hkQuadFloat32 hkIntSpaceUtil_s_aabb16Max;

// src: Havok SDK (hkAabb16, reduced)
struct __declspec(align(16)) hkAabb16
{
    hkUint16 m_min[3];   // 00
    hkUint16 m_key;      // 06
    hkUint16 m_max[3];   // 08
    hkUint16 m_key1;     // 0e
};

// src: Havok SDK (hkIntSpaceUtil)
class hkIntSpaceUtil
{
public:
    __forceinline void convertAabb(const hkAabb& aabb, hkAabb16& aabbOut) const
    {
        const hkQuadFloat32 zero = _mm_setzero_ps();
        const hkQuadFloat32 maxVal = hkIntSpaceUtil_s_aabb16Max;

        hkQuadFloat32 mi = _mm_mul_ps(_mm_add_ps(m_bitOffsetLow.m_quad, aabb.m_min.m_quad), m_bitScale.m_quad);
        hkQuadFloat32 ma = _mm_mul_ps(_mm_add_ps(m_bitOffsetHigh.m_quad, aabb.m_max.m_quad), m_bitScale.m_quad);
        mi = _mm_min_ps(maxVal, _mm_max_ps(zero, mi));
        ma = _mm_min_ps(maxVal, _mm_max_ps(zero, ma));

        __m128i imi = _mm_xor_si128(_mm_castps_si128(_mm_cmple_ps(hkIntVector_setConvertF32toS32_two31, mi)), _mm_cvttps_epi32(mi));
        __m128i ima = _mm_xor_si128(_mm_castps_si128(_mm_cmple_ps(hkIntVector_setConvertF32toS32_two31, ma)), _mm_cvttps_epi32(ma));
        imi = _mm_srai_epi32(_mm_slli_epi32(imi, 16), 16);
        ima = _mm_srai_epi32(_mm_slli_epi32(ima, 16), 16);
        _mm_store_si128((__m128i*)&aabbOut, _mm_packs_epi32(imi, ima));
    }

    hkVector4f m_bitOffsetLow;    // 00
    hkVector4f m_bitOffsetHigh;   // 10
    hkVector4f m_bitScale;        // 20
    hkVector4f m_bitScaleInv;     // 30
    hkAabb m_aabb;                // 40
};

// src: Havok SDK (hknpThreadSafetyCheck)
class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
};

// src: Havok SDK (hknpWorld, reduced)
class hknpWorld : public hkReferencedObject
{
public:
    void activateBodiesInAabb(const hkAabb& aabb);
    void activateBodiesInAabb(const hkAabb16& aabb);

    char pad010[0x180 - 0x10];
    hkIntSpaceUtil m_intSpaceUtil;                // 180
    char pad1e0[0x690 - 0x1e0];
    hknpThreadSafetyCheck m_threadSafetyCheck;    // 690
};

// Holds write access to a world for a scope.  src: reasoned name (Havok's HKNP write-access check)
struct hknpWriteAccessScope
{
    __forceinline hknpWriteAccessScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
    __forceinline ~hknpWriteAccessScope() { m_check.releaseWriteAccess(); }

    hknpThreadSafetyCheck& m_check;
};

void hknpWorld::activateBodiesInAabb(const hkAabb& aabb)
{
    hknpWriteAccessScope scope(m_threadSafetyCheck);
    {
        hkAabb16 aabb16;
        m_intSpaceUtil.convertAabb(aabb, aabb16);
        activateBodiesInAabb(aabb16);
    }
}
}   // namespace ns_hknpWorld_activateBodiesInAabb_hkAabb

// @f4 0x1414c0a30  Havok/physics/physics/dynamics/world/hknpWorld.cpp:1849
namespace ns_hknpWorld_activateBodiesInAabb_hkAabb16 {
extern "C" hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct __declspec(align(16)) hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};

struct hknpBodyId
{
    int m_value;
};

struct hknpMaterialId
{
    unsigned short m_value;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    unsigned int m_collisionFilterInfo;
    unsigned __int64 m_userData;
};

struct hknpCollisionFilter;

struct hknpBody
{
    char m_pad0[0x40];
    unsigned int m_flags;
    char m_pad1[0x34];
    unsigned short m_indexIntoActiveListOrDeactivatedIslandId;
    char m_pad2[0x16];
};

struct hknpBodyList
{
    hknpBody* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hknpBodyManager
{
    char m_pad0[0x10];
    hknpBodyList m_bodies;
    char m_pad1[0xA8];
};

struct hknpBodyIdList
{
    hknpBodyId* m_data;
    int m_size;
    int m_capacityAndFlags;
    hknpBodyId m_storage[512];

    hknpBodyIdList()
    {
        m_data = m_storage;
        m_size = 0;
        m_capacityAndFlags = (int)0x80000000 | 512;
    }

    ~hknpBodyIdList() { clearAndDeallocate(); }

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & (int)0x80000000) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

class hknpBroadPhase
{
public:
    struct AabbQuery
    {
        hkAabb16 m_aabb16;
        const hknpCollisionFilter* m_collisionFilter;
        hknpQueryFilterData m_filterData;
        const hknpBody* m_bodies;
    };

    virtual void reserved0();
    virtual void addBodies();
    virtual void removeBodies();
    virtual void markBodiesDirty();
    virtual void update();
    virtual void optimize();
    virtual void buildTaskGraph();
    virtual void getExtents();
    virtual void findAllPairs();
    virtual void findNewPairs();
    virtual void queryAabb(const AabbQuery& query, hknpBodyIdList& bodyIds);
};

class hknpDeactivationManager;

struct hknpThreadSafetyCheck
{
    char m_pad0[0x40];
};

void hknpThreadSafetyCheck_acquireReadAccess(hknpThreadSafetyCheck* check);
void hknpThreadSafetyCheck_releaseReadAccess(hknpThreadSafetyCheck* check);
void hknpThreadSafetyCheck_acquireWriteAccess(hknpThreadSafetyCheck* check);
void hknpThreadSafetyCheck_releaseWriteAccess(hknpThreadSafetyCheck* check);
void hknpDeactivationManager_markBodyForActivation(hknpDeactivationManager* manager, hknpBodyId bodyId);

struct WriteScope
{
    hknpThreadSafetyCheck* m_check;
    WriteScope(hknpThreadSafetyCheck* c) : m_check(c) { hknpThreadSafetyCheck_acquireWriteAccess(m_check); }
    ~WriteScope() { hknpThreadSafetyCheck_releaseWriteAccess(m_check); }
};

struct ReadScope
{
    hknpThreadSafetyCheck* m_check;
    ReadScope(hknpThreadSafetyCheck* c) : m_check(c) { hknpThreadSafetyCheck_acquireReadAccess(m_check); }
    ~ReadScope() { hknpThreadSafetyCheck_releaseReadAccess(m_check); }
};

class hknpWorld
{
public:
    void activateBodiesInAabb(const hkAabb16& aabb);
    void checkReadOnly() const { ReadScope readScope(const_cast<hknpThreadSafetyCheck*>(&m_threadSafetyCheck)); }
    hknpBroadPhase* getBroadPhase() const { checkReadOnly(); return m_broadPhase; }
    const hknpBody& getBody(hknpBodyId id) const { return m_bodyManager.m_bodies.m_data[id.m_value]; }

private:
    char m_padBase[0x10];
    hknpBodyManager m_bodyManager;
    char m_pad1[0xA0];
    hknpBroadPhase* m_broadPhase;
    char m_pad2[0x320];
    hknpDeactivationManager* m_deactivationManager;
    char m_pad3[0x1E8];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x1414c0a30
void hknpWorld::activateBodiesInAabb(const hkAabb16& aabb)
{
    WriteScope scope(&m_threadSafetyCheck);
    hknpBroadPhase* broadPhase = getBroadPhase();
    hknpBroadPhase::AabbQuery query;
    hknpBodyIdList bodyIds;
    query.m_aabb16 = aabb;
    query.m_filterData.m_collisionFilterInfo = 0;
    query.m_filterData.m_userData = 0;
    query.m_collisionFilter = 0;
    query.m_bodies = m_bodyManager.m_bodies.m_data;
    query.m_filterData.m_materialId.m_value = 0xFFFF;
    broadPhase->queryAabb(query, bodyIds);
    for (int i = 0; i < bodyIds.m_size; ++i)
    {
        hknpBodyId bodyId = bodyIds.m_data[i];
        const hknpBody* body = &getBody(bodyId);
        if (0 == (body->m_flags & 9) && body->m_indexIntoActiveListOrDeactivatedIslandId != 0xFFFF)
        {
            hknpDeactivationManager_markBodyForActivation(m_deactivationManager, bodyId);
        }
    }
}
}   // namespace ns_hknpWorld_activateBodiesInAabb_hkAabb16

// @f4 0x1414c0bb0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:1886
namespace ns_hknpWorld_activateBodiesInAabb_uint {
struct __declspec(align(16)) hkAabb16 {
    uint16_t min[3];
    uint16_t m_key;
    uint16_t max[3];
    uint16_t m_key1;
};

class Allocator;
extern Allocator hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* p, int numBytes) throw();   // frees a buffer
};

struct BodyIdArray {
    BodyIdArray() : data(storage), size(0), capacityAndFlags(0x80000200) {}
    ~BodyIdArray()
    {
        size = 0;
        if (capacityAndFlags >= 0)
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(data,(capacityAndFlags & 0x3fffffff) * 4);
        data = 0;
        capacityAndFlags = 0x80000000;
    }
    uint32_t* data;
    int32_t size;
    int32_t capacityAndFlags;
    uint32_t storage[512];
};

struct Query {
    Query()
    {
        filterInfo = 0;
        materialId = 0xffff;
        userData = 0;
        filter = 0;
        bodies = 0;
    }
    hkAabb16 aabb;
    void* filter;
    uint16_t materialId;
    uint32_t filterInfo;
    uint64_t userData;
    void* bodies;
};

struct hknpBroadPhase {
    virtual void unk00();
    virtual void addBodies();
    virtual void removeBodies();
    virtual void markBodiesDirty();
    virtual void update();
    virtual void optimize();
    virtual void buildTaskGraph();
    virtual void getExtents();
    virtual void findAllPairs();
    virtual void findNewPairs();
    virtual void queryAabb(const Query& query, BodyIdArray& bodyIds) throw();   // box query
};

class hknpCollisionFilter;
struct hknpModifierManager {
    char pad00[0x5e8];
    hknpCollisionFilter* filter;
};

struct hknpThreadSafetyCheck {
    void hknpThreadSafetyCheck_acquireReadAccess() throw();
    void hknpThreadSafetyCheck_releaseReadAccess() throw();
    void hknpThreadSafetyCheck_acquireWriteAccess() throw();
    void hknpThreadSafetyCheck_releaseWriteAccess() throw();
    char state[0x10];
};

struct ReadAccess {
    ReadAccess(hknpThreadSafetyCheck& c) : check(c) { check.hknpThreadSafetyCheck_acquireReadAccess(); }
    ~ReadAccess() { check.hknpThreadSafetyCheck_releaseReadAccess(); }
    hknpThreadSafetyCheck& check;
};

struct WriteAccess {
    WriteAccess(hknpThreadSafetyCheck& c) : check(c) { check.hknpThreadSafetyCheck_acquireWriteAccess(); }
    ~WriteAccess() { check.hknpThreadSafetyCheck_releaseWriteAccess(); }
    hknpThreadSafetyCheck& check;
};

class hknpBody;
struct hknpWorld {
    void* getFilter()
    {
        ReadAccess access(m_threadSafetyCheck);
        return modifierManager->filter;
    }
    char pad00[0x20];
    hknpBody* bodies;
    char pad28[0x128];
    hknpModifierManager* modifierManager;
    char pad158[0x20];
    hknpBroadPhase* m_broadPhase;
    char pad180[0x510];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    void activateBodiesInAabb(const hkAabb16& aabb, uint32_t collisionFilterInfo, uint8_t broadphaseLayer);
};

void hknpWorld_activateBodies(hknpWorld*, const BodyIdArray&, uint8_t) throw();

// Activates the bodies whose bounds overlap the box, for the given filter value and layer.
void hknpWorld::activateBodiesInAabb(const hkAabb16& aabb, uint32_t collisionFilterInfo, uint8_t broadphaseLayer)
{
    WriteAccess writeAccess(m_threadSafetyCheck);
    { ReadAccess readAccess(m_threadSafetyCheck); }
    BodyIdArray bodyIds;
    Query query;
    query.aabb = aabb;
    void* filter = getFilter();
    query.bodies = bodies;
    query.filter = filter;
    query.filterInfo = collisionFilterInfo;
    m_broadPhase->queryAabb(query, bodyIds);
    hknpWorld_activateBodies(this, bodyIds, broadphaseLayer);
}
}   // namespace ns_hknpWorld_activateBodiesInAabb_uint

// @f4 0x1414c0d00  Havok/physics/physics/dynamics/world/hknpWorld.cpp:1908
namespace ns_hknpWorld_activateBodies {
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

struct hknpCollisionFlags : public hkFlags<void, int>
{
    hknpCollisionFlags() : hkFlags<void, int>(0) {}
    hknpCollisionFlags(int s) : hkFlags<void, int>(s) {}

    hknpCollisionFlags operator&(const hknpCollisionFlags& other) const
    {
        return hknpCollisionFlags(get() & other.get());
    }
};

class hknpBody
{
public:
    enum Flags { IS_STATIC = 1, IS_KEYFRAMED = 8 };

    hkUint8 m_pad0[0x40];
    hknpCollisionFlags m_flags;
    hkUint8 m_pad44[0x78 - 0x44];
    hkUint16 m_motionId;
    hkUint8 m_pad7a[0x90 - 0x7a];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    template <bool WriteAccess>
    class Accessor
    {
    public:
        Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner)
        {
            if (WriteAccess)
                m_owner.acquireWriteAccess();
            else
                m_owner.acquireReadAccess();
        }
        ~Accessor()
        {
            if (WriteAccess)
                m_owner.releaseWriteAccess();
            else
                m_owner.releaseReadAccess();
        }

    private:
        hknpThreadSafetyCheck& m_owner;
    };
};

class hknpDeactivationManager
{
public:
    void markBodyForActivation(hknpBodyId bodyId);
};

namespace hknpBSBroadPhaseConfigUtil
{
    hkUint8 getBroadphaseLayer(const hknpBody& body);
    bool isCollisionEnabled(int layerA, int layerB);
}

class hknpWorld
{
public:
    void activateBodies(const hkArrayBase<hknpBodyId>& bodyIds, hkUint8 broadphaseLayer);

    hkUint8 m_pad0[0x20];
    hknpBody* m_bodies;
    hkUint8 m_pad28[0x4a0 - 0x28];
    hknpDeactivationManager* m_deactivationManager;
    hkUint8 m_pad4a8[0x690 - 0x4a8];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x1414c0d00
void hknpWorld::activateBodies(const hkArrayBase<hknpBodyId>& bodyIds, hkUint8 broadphaseLayer)
{
    hknpThreadSafetyCheck::Accessor<true> accessor(m_threadSafetyCheck);
    for (int i = 0; i < bodyIds.getSize(); i++)
    {
        const hknpBodyId bodyId = bodyIds[i];
        const hknpBody& body = m_bodies[int(bodyId.value())];
        if ((body.m_flags & hknpCollisionFlags(hknpBody::IS_STATIC | hknpBody::IS_KEYFRAMED)) == hknpCollisionFlags(0) && body.m_motionId != 0xffff &&
            hknpBSBroadPhaseConfigUtil::isCollisionEnabled(broadphaseLayer, hknpBSBroadPhaseConfigUtil::getBroadphaseLayer(body)))
        {
            m_deactivationManager->markBodyForActivation(bodyId);
        }
    }
}
}   // namespace ns_hknpWorld_activateBodies

// @f4 0x1414c0eb0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:2005
namespace ns_hknpWorld_linkBodyDeactivation {
struct hknpBodyId
{
    uint32_t m_serialAndIndex;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

class hknpDeactivationManager
{
public:
    void addBodyLink(hknpBodyId bodyIdA, hknpBodyId bodyIdB);
};

struct hknpReadAccessGuard
{
    hknpReadAccessGuard(hknpThreadSafetyCheck& check) throw() : m_check(check) { m_check.acquireReadAccess(); }
    ~hknpReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

struct hknpWriteAccessGuard
{
    hknpWriteAccessGuard(hknpThreadSafetyCheck& check) throw() : m_check(check) { m_check.acquireWriteAccess(); }
    ~hknpWriteAccessGuard() throw() { m_check.releaseWriteAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpWorld
{
public:
    void linkBodyDeactivation(hknpBodyId bodyIdA, hknpBodyId bodyIdB);

    bool isDeactivationEnabled() const
    {
        hknpReadAccessGuard guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return m_deactivationEnabled;
    }

    char pad000[0x498];
    bool m_deactivationEnabled;                         // 0x498
    char pad499[7];
    hknpDeactivationManager* m_deactivationManager;     // 0x4a0
    char pad4a8[0x690 - 0x4a8];
    hknpThreadSafetyCheck m_threadSafetyCheck;          // 0x690
};

// src: PC_PDB_2019 0x1414c0eb0
void hknpWorld::linkBodyDeactivation(hknpBodyId bodyIdA, hknpBodyId bodyIdB)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    isDeactivationEnabled();    // assert remnant: only the read-access check survives
    m_deactivationManager->addBodyLink(bodyIdA, bodyIdB);
}
}   // namespace ns_hknpWorld_linkBodyDeactivation

// @f4 0x1414c0f20  Havok/physics/physics/dynamics/world/hknpWorld.cpp:2016
namespace ns_hknpWorld_unlinkBodyDeactivation {
struct hknpBodyId
{
    int m_value;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

struct hknpReadAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpReadAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpReadAccessGuard()
    {
        m_check.releaseReadAccess();
    }
};

class hknpDeactivationManager
{
public:
    void removeBodyLink(hknpBodyId bodyIdA, hknpBodyId bodyIdB);
};

class hknpWorld
{
public:
    unsigned char m_padding00_4a0[0x4a0];
    hknpDeactivationManager* m_deactivationManager;
    unsigned char m_padding4a8_690[0x690 - 0x4a8];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void unlinkBodyDeactivation(hknpBodyId bodyIdA, hknpBodyId bodyIdB);
};

// src: PC_PDB_2019 0x1414c0f20
void hknpWorld::unlinkBodyDeactivation(hknpBodyId bodyIdA, hknpBodyId bodyIdB)
{
    hknpWriteAccessGuard writeGuard(m_threadSafetyCheck);
    {
        hknpReadAccessGuard readGuard(m_threadSafetyCheck);
    }
    m_deactivationManager->removeBodyLink(bodyIdA, bodyIdB);
}
}   // namespace ns_hknpWorld_unlinkBodyDeactivation

// @f4 0x1414c11b0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:2686
namespace ns_hknpWorld_garbageCollectInactiveCacheStreams {
class hknpThreadSafetyCheck {
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
    void acquireReadAccess();
    void releaseReadAccess();
};

class hkBlockStreamAllocator;
class hkThreadLocalBlockStreamAllocator;
class hkPrimaryCommandDispatcher;
class hknpCollisionCacheStream;
class hknpWorld;

struct hknpCommandGridCell {
    void* m_0;
    int m_8;
    int m_c;
    void* m_10;
    void* m_18;

    hknpCommandGridCell() : m_c(0), m_10(0) {}
};

class hknpCommandGrid {
public:
    hkArray<hknpCommandGridCell> m_cells;

    void init(int numCells) {
        m_cells.setSize(numCells);
        for (int i = 0; i < m_cells.getSize(); ++i) {
            hknpCommandGridCell& c = m_cells[i];
            c.m_0 = 0;
            c.m_c = 0;
            c.m_10 = 0;
        }
    }
};

class hknpSimulationThreadContext {
public:
    hkUint8 m_pad0[0x270];
    hkThreadLocalBlockStreamAllocator* m_alloc1; // +0x270
    hkThreadLocalBlockStreamAllocator* m_alloc2; // +0x278
    hkUint8 m_pad1[0x40];
    hkArray<void*> m_arr;                      // +0x2c0
    hkUint8 m_pad2[0x110];

    hknpSimulationThreadContext();
    void init(hknpWorld* world, hknpCommandGrid* grid, hkBlockStreamAllocator* alloc, int threadId, bool b1, bool b2);
    void dispatchCommands(hkPrimaryCommandDispatcher* dispatcher);
    void shutdownThreadContext(hkThreadLocalBlockStreamAllocator* a1, hkThreadLocalBlockStreamAllocator* a2);
};

class hknpDeactivationManager {
public:
    void garbageCollectAllInactiveCaches(const hknpSimulationThreadContext& ctx, hknpCollisionCacheStream* s1, hknpCollisionCacheStream* s2);
};

class hknpWorld {
public:
    hkUint8 m_pad0[0x158];
    hkBlockStreamAllocator* m_blockStreamAllocator; // +0x158
    hkUint8 m_pad1[0x90];
    hkUint8* m_cacheBase;                           // +0x1f0
    hkUint8 m_pad2[0x10];
    hkUint8 m_flag;                                 // +0x208
    hkUint8 m_pad3[0x297];
    hknpDeactivationManager* m_deactivationManager; // +0x4a0
    hkUint8 m_pad4[0x1e8];
    hknpThreadSafetyCheck m_threadSafetyCheck;      // +0x690

    void garbageCollectAllInactiveCaches();
};

struct hknpWriteAccessGuard {
    hknpThreadSafetyCheck* m_check;
    hknpWriteAccessGuard(hknpThreadSafetyCheck* c) : m_check(c) { m_check->acquireWriteAccess(); }
    ~hknpWriteAccessGuard() { m_check->releaseWriteAccess(); }
};

void hknpWorld::garbageCollectAllInactiveCaches() {
    hknpWriteAccessGuard guard(&m_threadSafetyCheck);
    m_threadSafetyCheck.acquireReadAccess();
    m_threadSafetyCheck.releaseReadAccess();
    hknpSimulationThreadContext threadContext;
    hknpCommandGrid grid;
    grid.init(1);
    threadContext.init(this, &grid, m_blockStreamAllocator, -1, true, m_flag != 0);
    m_deactivationManager->garbageCollectAllInactiveCaches(
        threadContext,
        (hknpCollisionCacheStream*)(m_cacheBase + 0x600),
        (hknpCollisionCacheStream*)(m_cacheBase + 0x700));
    threadContext.dispatchCommands(0);
    threadContext.shutdownThreadContext(threadContext.m_alloc1, threadContext.m_alloc2);
}
}   // namespace ns_hknpWorld_garbageCollectInactiveCacheStreams

// @f4 0x1414c13e0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:2576
namespace ns_hknpWorld_deleteAllCaches {
// src: PC_PDB_2019 0x1414c13e0
// PDB signature: hknpWorld::deleteAllCaches
// Bound symbol: ?deleteAllCaches@hknpWorld@@QEAAXXZ
// src: Havok 2014.1.0 hkBlockStreamBaseBlock.h/.inl, hkBlockStreamBaseStream.h/.inl,
//      hkBlockStreamBaseIterators.h/.inl, hkBlockStreamBaseRange.h/.inl,
//      hkBlockStream.h/.inl, hkThreadLocalBlockStreamAllocator.h, hkAabb16.h/.inl

class hkBlockStreamAllocator;
class hkPrimaryCommandDispatcher;
class hknpSpaceSplitter;

// src: Havok 2014.1.0 hkThreadLocalBlockStreamAllocator.h
class hkThreadLocalBlockStreamAllocator
{
public:
	__forceinline hkThreadLocalBlockStreamAllocator(hkBlockStreamAllocator* bsAllocator, int threadId)
		: m_blockStreamAllocator(bsAllocator), m_numFreeBlocks(0)
	{
		m_threadId = threadId;
	}

	__forceinline ~hkThreadLocalBlockStreamAllocator()
	{
		clear();
	}

	void clear();

	int m_threadId;
	int m_pad4;
	hkPadSpu<hkBlockStreamAllocator*> m_blockStreamAllocator;
	hkPadSpu<int> m_numFreeBlocks;
	int m_pad14;
	void* m_freeBlocks[8];
};

namespace hkBlockStreamBase
{
	class Stream;

	// src: Havok 2014.1.0 hkBlockStreamBaseBlock.h/.inl
	struct Block
	{
		enum
		{
			BLOCK_TOTAL_SIZE = 1024 * 4,
			BLOCK_HEADER_SIZE = 32,
			BLOCK_DATA_SIZE = BLOCK_TOTAL_SIZE - BLOCK_HEADER_SIZE,
			BLOCK_ALIGNMENT = 128,
		};

		typedef hkUint16 CountType;

		__forceinline void* begin() { return m_data; }
		__forceinline const void* begin() const { return m_data; }

		uint8_t m_header[BLOCK_HEADER_SIZE];
		uint8_t m_data[BLOCK_DATA_SIZE];
	};

	// src: Havok 2014.1.0 hkBlockStreamBaseStream.h/.inl
	class Stream
	{
	public:
		typedef hkThreadLocalBlockStreamAllocator Allocator;

		__forceinline Stream(Allocator* tlAllocator, bool zeroNewBlocks = false)
		{
			initBlockStream(tlAllocator, zeroNewBlocks);
		}

		__forceinline Stream() {}
		__forceinline ~Stream() {}

		void initBlockStream(Allocator* tlAllocator, bool zeroNewBlocks = false);
		void reset(Allocator* __restrict tlAllocator);
		void clear(Allocator* __restrict tlAllocator);

		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<Block*, 24> m_blocks;
	};

	// src: Havok 2014.1.0 hkBlockStreamBaseIterators.h/.inl
	class Writer
	{
	public:
		__forceinline void* reserveBytes(int numBytes)
		{
			int nextLocation = m_currentByteLocation + numBytes;
			if (nextLocation <= Block::BLOCK_DATA_SIZE)
			{
				return static_cast<char*>(m_currentBlock->begin()) + m_currentByteLocation;
			}
			else
			{
				return allocateAndAccessNewBlock();
			}
		}

		__forceinline void advance(int numBytes)
		{
			int nextLocation = m_currentByteLocation + numBytes;
			int numElements = m_currentBlockNumElems + 1;

			m_currentByteLocation = nextLocation;
			m_currentBlockNumElems = numElements;
		}

		hkPadSpu<Stream*> m_blockStream;
		hkPadSpu<Block*> m_currentBlock;
		hkPadSpu<int> m_currentByteLocation;
		hkPadSpu<int> m_currentBlockNumElems;

	protected:
		void* allocateAndAccessNewBlock();
	};

	// src: Havok 2014.1.0 hkBlockStreamBaseRange.h / hkBlockStreamBaseRange.inl
	class Range
	{
	public:
		__forceinline Range()
			: m_numElements(0)
		{
		}

		__forceinline void clearRange()
		{
			m_startBlock = 0;
			m_numElements = 0;
		}

		__forceinline bool isEmpty() const
		{
			return m_numElements == 0;
		}

		__forceinline void setStartPoint(const Writer* __restrict writer)
		{
			Block* currentBlock = writer->m_currentBlock;
			Block::CountType startByteLocation = Block::CountType(writer->m_currentByteLocation);
			Block::CountType startBlockNumElements = Block::CountType(writer->m_currentBlockNumElems);
			int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);

			m_startBlock = currentBlock;
			m_startByteLocation = startByteLocation;
			m_startBlockNumElements = startBlockNumElements;
			m_numElements = numElements;
		}

		void setEndPoint(const Writer* __restrict writer);

		Block* m_startBlock;
		Block::CountType m_startByteLocation;
		Block::CountType m_startBlockNumElements;
		hkInt32 m_numElements;
	};

	class __declspec(align(16)) LinkedRange : public Range
	{
	public:
		__forceinline LinkedRange()
			: Range(), m_next(0)
		{
		}

		__forceinline void clearRange()
		{
			Range::clearRange();
			m_next = 0;
		}

		template <typename T>
		__forceinline void appendPersistentRange(T* range)
		{
			if (m_numElements == 0)
			{
				*(this) = *range;
				return;
			}
			range->m_next = m_next;
			m_next = range;
		}

		LinkedRange* m_next;
	};
}

// src: Havok 2014.1.0 hkBlockStream.h/.inl
template <typename T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
	__forceinline hkBlockStream(Allocator* tlAllocator, bool zeroNewBlocks = false)
		: hkBlockStreamBase::Stream(tlAllocator, zeroNewBlocks)
	{
	}

	__forceinline hkBlockStream()
		: hkBlockStreamBase::Stream()
	{
	}

	__forceinline ~hkBlockStream()
	{
	}

	class Writer : public hkBlockStreamBase::Writer
	{
	public:
		template <typename T2>
		__forceinline T2* reserve()
		{
			return (T2*)hkBlockStreamBase::Writer::reserveBytes(sizeof(T2));
		}
	};
};

struct hknpBodyIdPair
{
	uint32_t m_bodyA_m_value;
	uint32_t m_bodyB_m_value;
};

struct hkCommand {};

class hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
};

class hknpCollisionCacheStream : public hkBlockStreamBase::Stream
{
public:
	__forceinline hknpCollisionCacheStream(hkThreadLocalBlockStreamAllocator* alloc)
		: hkBlockStreamBase::Stream(alloc)
	{
	}
};

// src: PC_PDB_2019 hknpCommandGrid : hknpGrid<hkBlockStreamBase::LinkedRange>
template <typename T>
class hknpGrid
{
public:
	__forceinline void setSize(int numCells)
	{
		m_entries.setSize(numCells);
		clearGrid();
	}

	__forceinline void clearGrid()
	{
		for (int i = 0; i < m_entries.getSize(); ++i)
		{
			m_entries[i].clearRange();
		}
	}

	hkArray<T> m_entries;
};

class hknpCommandGrid : public hknpGrid<hkBlockStreamBase::LinkedRange>
{
};

// src: PC_PDB_2019 hkBlockStreamCommandWriter
struct hkBlockStreamCommandWriter
{
	uint8_t m_pad00[0x10];
	hkBlockStream<hkCommand>::Writer m_writer;
};

class hknpWorld;

// src: PC_PDB_2019 hknpSimulationThreadContext
class hknpSimulationThreadContext
{
public:
	hknpSimulationThreadContext();

	void init(hknpWorld* world, hknpCommandGrid* grid, hkBlockStreamAllocator* alloc, int threadId, bool flag1, bool flag2);
	void dispatchCommands(hkPrimaryCommandDispatcher* dispatcher);
	void shutdownThreadContext(hkThreadLocalBlockStreamAllocator* alloc1, hkThreadLocalBlockStreamAllocator* alloc2);

	__forceinline void openCommandRange()
	{
		m_currentGridEntryRange.setStartPoint(&m_commandWriter->m_writer);
	}

	__forceinline void flushCommands()
	{
		m_currentGridEntryRange.setEndPoint(&m_commandWriter->m_writer);
		hkBlockStream<hkCommand>::Writer& writer = m_commandWriter->m_writer;
		if (!m_currentGridEntryRange.isEmpty())
		{
			hkBlockStreamBase::LinkedRange* head = &m_commandGrid->m_entries[0];
			if (head->isEmpty())
			{
				*head = m_currentGridEntryRange;
			}
			else
			{
				hkBlockStreamBase::LinkedRange* dst = writer.reserve<hkBlockStreamBase::LinkedRange>();
				*dst = m_currentGridEntryRange;
				head->appendPersistentRange(dst);
				writer.advance(sizeof(hkBlockStreamBase::LinkedRange));
			}
		}
		m_currentGridEntryRange.setStartPoint(&m_commandWriter->m_writer);
	}

	uint8_t m_pad000[0x270];
	hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_tempAllocator;
	hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_heapAllocator;
	uint8_t m_pad280[0x20];
	hkBlockStream<hkCommand> m_commandBlockStream;
	hkPadSpu<hkBlockStreamCommandWriter*> m_commandWriter;
	hkPadSpu<hknpCommandGrid*> m_commandGrid;
	hkBlockStreamBase::LinkedRange m_currentGridEntryRange;
	uint8_t m_pad3D0[0x10];
};

class hknpThreadSafetyCheck
{
public:
	struct WriteLock
	{
		__forceinline WriteLock(hknpThreadSafetyCheck* check)
			: m_check(check)
		{
			m_check->acquireWriteAccess();
		}

		__forceinline ~WriteLock()
		{
			m_check->releaseWriteAccess();
		}

		hknpThreadSafetyCheck* m_check;
	};

	void acquireWriteAccess();
	void releaseWriteAccess();
	void acquireReadAccess();
	void releaseReadAccess();
};

class hknpDeactivatedIsland
{
public:
	void deleteAllCaches();

	uint8_t m_pad00[0x59];
	hkBool m_isMarkedForActivation;
};

class hknpDeactivationManager
{
public:
	void activateMarkedIslands(bool flag);
	void moveActivatedCaches(const hknpSimulationThreadContext& ctx, hknpCollisionCacheStream* stream1, hknpCollisionCacheStream* stream2, hkBlockStream<hknpBodyIdPair>* bodyPairs, hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator>* ranges);

	uint8_t m_pad00[0x18];
	hkArray<hknpDeactivatedIsland*> m_deactivatedIslands;
	uint8_t m_pad28[0x30];
	hkArray<hkUint16> m_islandsMarkedForActivation;
	uint8_t m_pad68[0x40];
	hkArray<hknpBodyIdPair> m_activatedBodyPairsWithoutCache;
	hkArray<hknpCollisionCacheRange> m_newActivatedCacheRanges;
};

// src: PC_PDB_2019 hknpCollisionCacheManager
struct hknpCollisionCacheManager
{
	hknpCollisionCacheStream m_cacheStream;
	hknpCollisionCacheStream m_childCacheStream;
	hknpCollisionCacheStream m_mergeCacheStream;
	hknpCollisionCacheStream m_mergeChildCacheStream;
	hknpCollisionCacheStream m_newCacheStream;
	hknpCollisionCacheStream m_newChildCacheStream;
	hknpCollisionCacheStream m_inactiveCacheStream;
	hknpCollisionCacheStream m_inactiveChildCacheStream;
	uint8_t m_pad800[0x410];
	hknpGrid<hkBlockStreamBase::Range> m_cacheGrid;
	hknpGrid<hkBlockStreamBase::Range> m_mergeCacheGrid;
};

// src: PC_PDB_2019 hknpBody (m_flags is hknpCollisionFlags, a 32-bit hkFlags)
class hknpBody
{
public:
	enum FlagsEnum
	{
		IS_STATIC = 1 << 0
	};

	__forceinline bool isStatic() const { return m_flags.anyIsSet(IS_STATIC) != 0; }

	uint8_t m_transform[0x40];
	hkFlags<FlagsEnum, hkUint32> m_flags;
	uint8_t m_pad44[0x4c];
};

// src: Havok 2014.1.0 hkAabb16.h / hkAabb16.inl
struct hkAabb16
{
	__forceinline void setEmptyKeyUnchanged()
	{
		m_min[0] = m_min[1] = m_min[2] = 0xffff;
		m_max[0] = m_max[1] = m_max[2] = 0;
	}

	hkUint16 m_min[3];
	hkUint16 m_key;
	hkUint16 m_max[3];
	hkUint16 m_key1;
};

class hknpBodyManager
{
public:
	void rebuildActiveBodyArray();
	void rebuildBodyIdToCellIndexMap();

	uint8_t m_pad00[0x10];
	hkArray<hknpBody> m_bodies;
	uint8_t m_pad20[0x08];
	hkArray<hkAabb16> m_previousAabbs;
};

class hknpMotionManager
{
public:
	void rebuildMotionHistogram(const hknpSpaceSplitter& splitter);
};

class hknpWorld
{
public:
	void deleteAllCaches();

	uint8_t m_pad000[0x10];
	hknpBodyManager m_bodyManager;
	uint8_t m_pad048[0x90];
	hknpMotionManager m_motionManager;
	uint8_t m_pad0D9[0x7f];
	hkBlockStreamAllocator* m_blockStreamAllocator;
	uint8_t m_pad160[0x10];
	hknpSpaceSplitter* m_spaceSplitter;
	uint8_t m_pad178[0x78];
	hknpCollisionCacheManager* m_collisionCacheManager;
	uint8_t m_pad1F8[0x10];
	hkBool m_enableDeactivation;
	uint8_t m_pad209[0x297];
	hknpDeactivationManager* m_deactivationManager;
	uint8_t m_pad4A8[0x1e8];
	hknpThreadSafetyCheck m_threadSafetyCheck;
};

void hknpWorld::deleteAllCaches()
{
	hknpThreadSafetyCheck::WriteLock writeLock(&m_threadSafetyCheck);
	m_threadSafetyCheck.acquireReadAccess();
	m_threadSafetyCheck.releaseReadAccess();

	for (int i = 0; i < m_deactivationManager->m_deactivatedIslands.getSize(); ++i)
	{
		hknpDeactivatedIsland* island = m_deactivationManager->m_deactivatedIslands[i];
		if (island)
		{
			island->deleteAllCaches();
			if (!island->m_isMarkedForActivation)
			{
				island->m_isMarkedForActivation = true;
				m_deactivationManager->m_islandsMarkedForActivation.pushBack(static_cast<hkUint16>(i));
			}
		}
	}

	m_deactivationManager->m_newActivatedCacheRanges.clear();
	m_deactivationManager->m_activatedBodyPairsWithoutCache.clear();

	hkThreadLocalBlockStreamAllocator heapAllocator(m_blockStreamAllocator, -1);

	m_collisionCacheManager->m_cacheGrid.clearGrid();

	m_collisionCacheManager->m_cacheStream.reset(&heapAllocator);
	m_collisionCacheManager->m_childCacheStream.reset(&heapAllocator);
	m_collisionCacheManager->m_inactiveCacheStream.reset(&heapAllocator);
	m_collisionCacheManager->m_inactiveChildCacheStream.reset(&heapAllocator);
	m_collisionCacheManager->m_newCacheStream.reset(&heapAllocator);
	m_collisionCacheManager->m_newChildCacheStream.reset(&heapAllocator);

	m_collisionCacheManager->m_mergeCacheGrid.clearGrid();

	m_collisionCacheManager->m_mergeCacheStream.reset(&heapAllocator);
	m_collisionCacheManager->m_mergeChildCacheStream.reset(&heapAllocator);

	for (int i = 0; i < m_bodyManager.m_bodies.getSize(); ++i)
	{
		const hknpBody& body = m_bodyManager.m_bodies[i];
		if (!body.isStatic())
		{
			m_bodyManager.m_previousAabbs[i].setEmptyKeyUnchanged();
		}
	}

	{
		hknpSimulationThreadContext threadContext;
		hknpCommandGrid grid;
		grid.setSize(1);
		threadContext.init(this, &grid, m_blockStreamAllocator, -1, true, m_enableDeactivation);

		hknpCollisionCacheStream activatedCdCaches(threadContext.m_heapAllocator);
		hknpCollisionCacheStream activatedChildCdCaches(threadContext.m_heapAllocator);
		hkBlockStream<hknpBodyIdPair> newPairs(threadContext.m_heapAllocator);

		threadContext.openCommandRange();
		m_deactivationManager->activateMarkedIslands(true);
		m_deactivationManager->moveActivatedCaches(threadContext, &activatedCdCaches, &activatedChildCdCaches, &newPairs, 0);
		threadContext.flushCommands();

		newPairs.clear(threadContext.m_heapAllocator);
		activatedCdCaches.clear(threadContext.m_heapAllocator);
		activatedChildCdCaches.clear(threadContext.m_heapAllocator);

		threadContext.dispatchCommands(0);
		threadContext.shutdownThreadContext(threadContext.m_tempAllocator, threadContext.m_heapAllocator);
	}

	m_bodyManager.rebuildActiveBodyArray();
	m_bodyManager.rebuildBodyIdToCellIndexMap();
	m_motionManager.rebuildMotionHistogram(*m_spaceSplitter);

	m_threadSafetyCheck.acquireReadAccess();
	m_threadSafetyCheck.releaseReadAccess();
}
}   // namespace ns_hknpWorld_deleteAllCaches

// @f4 0x1414c1b50  Havok/physics/physics/dynamics/world/hknpWorld.cpp:2406
namespace ns_hknpWorld_getEventSignal {
struct hknpEventType
{
    enum Enum : int;
};

struct hknpEventSignal;

class hknpEventDispatcher : public hkReferencedObject
{
public:
    hknpEventSignal& getSignal(hknpEventType::Enum eventType);
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    class ScopedWriteAccess
    {
    public:
        __forceinline explicit ScopedWriteAccess(hknpThreadSafetyCheck* check) : m_check(check)
        {
            m_check->acquireWriteAccess();
        }

        __forceinline ~ScopedWriteAccess() { m_check->releaseWriteAccess(); }

    private:
        hknpThreadSafetyCheck* m_check;
    };

private:
    unsigned char m_storage[0x40];
};

class hknpWorld : public hkReferencedObject
{
public:
    hknpEventSignal& getEventSignal(hknpEventType::Enum eventType);

private:
    unsigned char m_worldState[0x648 - 0x10];
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    unsigned char m_simulationState[0x690 - 0x650];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x1414c1b50
hknpEventSignal& hknpWorld::getEventSignal(hknpEventType::Enum eventType)
{
    hknpThreadSafetyCheck::ScopedWriteAccess access(&m_threadSafetyCheck);
    return m_eventDispatcher->getSignal(eventType);
}
}   // namespace ns_hknpWorld_getEventSignal

// @f4 0x1414c1bb0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:2397
namespace ns_hknpWorld_getEventSignal_hknpBodyId {
// src: PC_PDB_2019 0x1414c1bb0  hknpWorld::getEventSignal (Havok 2014.1, hknpWorld.inl)

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
};

struct hknpEventType
{
    enum Enum { DUMMY };
};

struct hknpEventSignal;

class hknpEventDispatcher
{
public:
    hknpEventSignal& getSignal(hknpEventType::Enum type, hknpBodyId id);
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
    hkUint8 m_state[0x10];
};

struct hknpWriteScope
{
    __forceinline hknpWriteScope(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireWriteAccess(); }
    __forceinline ~hknpWriteScope() { m_check->releaseWriteAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpWorld
{
public:
    hknpEventSignal& getEventSignal(hknpEventType::Enum type, hknpBodyId id);
    __forceinline hknpEventDispatcher* getEventDispatcher() const { return m_eventDispatcher; }

    hkUint8 m_pad0[0x648];
    hknpEventDispatcher* m_eventDispatcher;
    hkUint8 m_pad1[0x690 - 0x650];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

hknpEventSignal& hknpWorld::getEventSignal(hknpEventType::Enum eventType, hknpBodyId id)
{
    hknpWriteScope scope(m_threadSafetyCheck);
    return getEventDispatcher()->getSignal(eventType, id);
}
}   // namespace ns_hknpWorld_getEventSignal_hknpBodyId

// @f4 0x1414c1c10  Havok/physics/physics/dynamics/world/hknpWorld.cpp:3253
namespace ns_hknpWorld_getActionManager {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long idx);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual void Unknown00();
    virtual void* BlockAlloc(int bytes);
};

struct hkMemoryRouter {
    char pad00[0x58];
    hkMemoryAllocator* heap;
};

struct hknpThreadSafetyCheck {
    void hknpThreadSafetyCheck_acquireWriteAccess() throw();
    void hknpThreadSafetyCheck_releaseWriteAccess() throw();
    char pad[8];
};

struct hknpWorld;

struct Guard {
    explicit Guard(hknpThreadSafetyCheck* l) throw() : lock(l) { lock->hknpThreadSafetyCheck_acquireWriteAccess(); }
    ~Guard() throw() { lock->hknpThreadSafetyCheck_releaseWriteAccess(); }
    hknpThreadSafetyCheck* lock;
};

struct hknpActionManager {
    void* hknpActionManager_ctor(hknpWorld* owner) throw();
    char pad[0x50];
};

struct hknpWorld {
    char pad00[0x680];
    hknpActionManager* m_actionManager;     // 0x680
    char pad688[8];
    hknpThreadSafetyCheck m_threadSafetyCheck;            // 0x690

    hknpActionManager* hknpWorld_getActionManager();
};

hknpActionManager* hknpWorld::hknpWorld_getActionManager()
{
    Guard guard(&m_threadSafetyCheck);
    if (!m_actionManager)
    {
        hknpActionManager* obj = (hknpActionManager*)static_cast<hkMemoryRouter*>(imp_TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->BlockAlloc(0x50);
        if (obj)
            obj = (hknpActionManager*)obj->hknpActionManager_ctor(this);
        m_actionManager = obj;
    }
    return m_actionManager;
}
}   // namespace ns_hknpWorld_getActionManager

// @f4 0x1414c1c90  Havok/physics/physics/dynamics/world/hknpWorld.cpp:3266
namespace ns_hknpWorld_shiftWorld {
// src: PC_PDB_2019 hkVector4f
class hkVector4f;
// src: RTTI
class hknpWorld;

// src: PC_PDB_2019 hknpThreadSafetyCheck
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();  // src: PC_PDB_2019 0x1414b2500
    void releaseReadAccess();  // src: PC_PDB_2019 0x1414b2640
    void acquireWriteAccess();  // src: PC_PDB_2019 0x1414b2700
    void releaseWriteAccess();  // src: PC_PDB_2019 0x1414b28c0
};

// src: PC_PDB_2019 hknpWorldShiftUtil
class hknpWorldShiftUtil
{
public:
    static void shiftWorld(hknpWorld* world, const hkVector4f& offset);  // src: PC_PDB_2019 0x141789330
};

struct WriteScope
{
    explicit WriteScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
    ~WriteScope() { m_check.releaseWriteAccess(); }
    hknpThreadSafetyCheck& m_check;
};

struct ReadScope
{
    explicit ReadScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~ReadScope() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

// src: RTTI
class hknpWorld
{
public:
    void shiftWorld(const hkVector4f& offset);

    char pad_0[0x690];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x1414c1c90
void hknpWorld::shiftWorld(const hkVector4f& offset)
{
    WriteScope writeScope(m_threadSafetyCheck);
    {
        ReadScope readScope(m_threadSafetyCheck);
    }
    hknpWorldShiftUtil::shiftWorld(this, offset);
}
}   // namespace ns_hknpWorld_shiftWorld

// @f4 0x1414c1d00  Havok/physics/physics/dynamics/world/hknpWorld.cpp:3277
namespace ns_hknpWorld_shiftBroadPhase {
class hkVector4f;
struct hknpBodyId;
struct hkContainerHeapAllocator;
template <typename T, typename Allocator> class hkArray;

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    char m_data[8];
};

class hknpWorld;

class hknpWorldShiftUtil
{
public:
    static void shiftBroadPhase(hknpWorld* world, const hkVector4f& requestedCenterPos, hkVector4f& effectiveCenterPosOut,
                                hkArray<hknpBodyId, hkContainerHeapAllocator>* bodiesOutsideTheBroadPhase);
};

struct hknpWriteScope
{
    hknpWriteScope(hknpThreadSafetyCheck& c) : m_check(c) { m_check.acquireWriteAccess(); }
    ~hknpWriteScope() { m_check.releaseWriteAccess(); }
    hknpThreadSafetyCheck& m_check;
};
struct hknpReadScope
{
    hknpReadScope(hknpThreadSafetyCheck& c) : m_check(c) { m_check.acquireReadAccess(); }
    ~hknpReadScope() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};
// src: PC_PDB_2019 (layout: m_threadSafetyCheck at 0x690)
class hknpWorld
{
public:
    void shiftBroadPhase(const hkVector4f& requestedCenterPos, hkVector4f& effectiveCenterPosOut,
                         hkArray<hknpBodyId, hkContainerHeapAllocator>* bodiesOutsideTheBroadPhase);

    char m_pad0[0x690];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x1414c1d00
void hknpWorld::shiftBroadPhase(const hkVector4f& requestedCenterPos, hkVector4f& effectiveCenterPosOut,
                                hkArray<hknpBodyId, hkContainerHeapAllocator>* bodiesOutsideTheBroadPhase)
{
    hknpWriteScope ws(m_threadSafetyCheck);
    { hknpReadScope rs(m_threadSafetyCheck); }
    hknpWorldShiftUtil::shiftBroadPhase(this, requestedCenterPos, effectiveCenterPosOut, bodiesOutsideTheBroadPhase);
}
}   // namespace ns_hknpWorld_shiftBroadPhase

// @f4 0x1414c1d90  Havok/physics/physics/dynamics/world/hknpWorld.cpp:2415
namespace ns_hknpWorld_updateBroadPhase {
class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
    void acquireReadAccess();
    void releaseReadAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

struct hknpReadAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpReadAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpReadAccessGuard()
    {
        m_check.releaseReadAccess();
    }
};

class hknpBroadPhase
{
public:
    virtual ~hknpBroadPhase();
    virtual void op1();
    virtual void op2();
    virtual void op3();
    virtual void update(void* bodies, int flag);
};

class hknpBody;
class hknpBodyManager
{
public:
    unsigned char m_padding00_10[0x10];
    hknpBody* m_bodies;
};

class hknpWorld
{
public:
    unsigned char m_padding00_10[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char m_padding28_178[0x178 - 0x28];
    hknpBroadPhase* m_broadPhase;
    unsigned char m_padding180_690[0x690 - 0x180];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void updateBroadPhase();
};

// src: PC_PDB_2019 0x1414c1d90
void hknpWorld::updateBroadPhase()
{
    hknpWriteAccessGuard writeGuard(m_threadSafetyCheck);
    {
        hknpReadAccessGuard readGuard(m_threadSafetyCheck);
    }
    m_broadPhase->update(m_bodyManager.m_bodies, 1);
}
}   // namespace ns_hknpWorld_updateBroadPhase

// @f4 0x1414c1e00  Havok/physics/physics/dynamics/world/hknpWorld.cpp:2425
namespace ns_hknpWorld_optimizeBroadPhase {
struct hknpBodyId;
struct hknpBody;

class hknpBroadPhase {
public:
    enum UpdateMode : int;

    virtual ~hknpBroadPhase();
    virtual void addBodies(const hknpBodyId* ids, int count, hknpBody* bodies) = 0;
    virtual void removeBodies(const hknpBodyId* ids, int count, hknpBody* bodies) = 0;
    virtual void markBodiesDirty(hknpBodyId* ids, int count) = 0;
    virtual void update(hknpBody* bodies, UpdateMode mode) = 0;
    virtual void optimize(hknpBody* bodies);
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

private:
    unsigned char m_state[0x40];
};

class hknpBodyManager {
public:
    hknpBody* accessBodyBuffer() { return m_bodies; }

private:
    unsigned char m_bodySlots[0x10];
    hknpBody* m_bodies;
    unsigned char m_remainingState[0xb0];
};

class hknpWorld : public hkReferencedObject {
public:
    void optimizeBroadPhase();

private:
    class ScopedReadAccess {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

    class ScopedWriteAccess {
    public:
        explicit ScopedWriteAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
        ~ScopedWriteAccess() { m_check.releaseWriteAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

    hknpBodyManager& accessBodyManager()
    {
        ScopedReadAccess access(m_threadSafetyCheck);
        return m_bodyManager;
    }

    hknpBodyManager m_bodyManager;
    unsigned char m_stateBeforeBroadPhase[0xa0];
    hknpBroadPhase* m_broadPhase;
    unsigned char m_stateBeforeThreadCheck[0x510];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x1414c1e00
void hknpWorld::optimizeBroadPhase()
{
    ScopedWriteAccess access(m_threadSafetyCheck);
    m_broadPhase->optimize(accessBodyManager().accessBodyBuffer());
}
}   // namespace ns_hknpWorld_optimizeBroadPhase

// @f4 0x1414c1e60  Havok/physics/physics/dynamics/world/hknpWorld.cpp:1808
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpWorld_freeDestroyedObjects {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x1414c1e60 (symbol map: hknpWorld::freeDestroyedObjects(), hknpThreadSafetyCheck::acquire/release
//      Read/WriteAccess, hknpDeactivationManager::removeInvalidBodiesScheduledForDeactivation and
//      activateMarkedIslands, hknpBodyManager::freeDestroyedBodyIds, hknpMotionManager::deleteMarkedMotions,
//      hknpConstraintManager::freeDestroyedConstraintIds, static hknpCollisionCacheManager::filterBodyPairs)

struct hknpBodyIdPair;

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    uint8_t unk00[0x10];
};

// Holds read access to a world for its lifetime.
class hknpReadAccess
{
public:
    hknpReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~hknpReadAccess() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

// Holds write access to a world for its lifetime.
class hknpWriteAccess
{
public:
    hknpWriteAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
    ~hknpWriteAccess() { m_check.releaseWriteAccess(); }

    hknpThreadSafetyCheck& m_check;
};

class hknpBodyManager
{
public:
    int freeDestroyedBodyIds();

    uint8_t unk00[0xc8];
};

class hknpMotionManager
{
public:
    int deleteMarkedMotions();

    uint8_t unk00[0x48];
};

class hknpConstraintManager
{
public:
    int freeDestroyedConstraintIds();

    uint8_t unk00[0x10];
};

class hknpDeactivationManager
{
public:
    void removeInvalidBodiesScheduledForDeactivation();
    void activateMarkedIslands(bool b);
};

class hknpWorld;

class hknpCollisionCacheManager
{
public:
    static void filterBodyPairs(hknpWorld* world, hkArray<hknpBodyIdPair>& pairs);

    uint8_t unk000[0xc00];
    hkArray<hknpBodyIdPair> m_newPairs;   // c00
};

class hknpWorld
{
public:
    void freeDestroyedObjects();

    hknpBodyManager* getBodyManager()
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return &m_bodyManager;
    }

    uint8_t unk000[0x10];
    hknpBodyManager m_bodyManager;                        // 10
    hknpMotionManager m_motionManager;                    // d8
    hknpConstraintManager m_constraintManager;            // 120
    uint8_t unk130[0x1f0 - 0x130];
    hknpCollisionCacheManager* m_collisionCacheManager;   // 1f0
    uint8_t unk1f8[0x4a0 - 0x1f8];
    hknpDeactivationManager* m_deactivationManager;       // 4a0
    uint8_t unk4a8[0x690 - 0x4a8];
    hknpThreadSafetyCheck m_threadSafetyCheck;            // 690
};

void hknpWorld::freeDestroyedObjects()
{
    hknpWriteAccess access(m_threadSafetyCheck);

    hknpBodyManager* bodyManager = getBodyManager();
    m_deactivationManager->removeInvalidBodiesScheduledForDeactivation();
    m_deactivationManager->activateMarkedIslands(true);
    bodyManager->freeDestroyedBodyIds();
    m_motionManager.deleteMarkedMotions();
    m_constraintManager.freeDestroyedConstraintIds();
    hknpCollisionCacheManager::filterBodyPairs(this, m_collisionCacheManager->m_newPairs);
}
}   // namespace ns_hknpWorld_freeDestroyedObjects
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414c1f10  Havok/physics/physics/dynamics/world/hknpWorld.cpp:2553
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpWorld_setTraceDispatcher {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setTraceDispatcher@hknpWorld@@QEAAPEAVhkSecondaryCommandDispatcher@@PEAV2@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/World/hknpWorld.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0, class T1> struct hkSignal2;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
template<class T0> class hkFixedArray;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
template<class T0> class hkRelArray;
template<int V0> struct hknpMxContactJacobianBase;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
struct hkAabb16;
class hkBitField;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkCriticalSection;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal;
struct hkSignal0;
struct hkSlot;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hkUnionFind;
namespace hkcdGsk {
	struct Cache;
}
struct hkcdRay;
class hkcdVertex;
struct hknpAabbQuery;
class hknpAction;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
struct hknpCdBody;
class hknpCdPairStream;
struct hknpClosestPointsQuery;
struct hknpCollisionCache;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
struct hknpCollisionCacheType;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
struct hknpCollisionPair;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
struct hknpCollisionQueryType;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactJacobian;
struct hknpContactSolverType;
class hknpConvexPolytopeShape;
class hknpConvexShape;
class hknpCsAbstractJacGrid;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpCsUint8Writer;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
struct hknpDeactivationState;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
struct hknpEvent;
class hknpEventDispatcher;
struct hknpEventHandlerInput;
struct hknpEventSignal;
struct hknpEventType;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
struct hknpManifold;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifier;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
struct hknpPointQuery;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
class hknpShape;
struct hknpShapeCastQuery;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
struct hknpShapeKeyPath;
class hknpShapeManager;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
struct hknpShapeType;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
struct hknpSolverStep;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
	hkArray<unsigned int,hkContainerHeapAllocator> m_words;
	int m_numBits;
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<> class hkBlockStream<char> : public hkBlockStreamBase::Stream
{
public:
};
class hkIntSpaceUtil
{
public:
	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
class hknpBodyManager
{
public:
	struct PropertyBuffer;
	struct ScheduledBodyChange;
	enum ScheduledBodyFlagsEnum {};
	hknpWorld* m_world;
	hknpMotionManager* m_motionManager;
	hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;
	hkBool m_bodyBufferIsUserOwned;
	hknpBodyId m_firstFreeBodyId;
	hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;
	hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;
	unsigned int m_numAllocatedBodies;
	unsigned int m_numMarkedBodies;
	unsigned int m_peakBodyIndex;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;
	hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
	hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;
	hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};
class hknpConstraintManager
{
public:
	hknpWorld* m_world;
	hknpConstraint* m_constraintBuffer;
	unsigned int m_capacity;
	hkBool m_constraintBufferIsUserOwned;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstDestroyedConstraintId;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstFreeConstraintId;
	unsigned int m_numAllocatedConstraints;
	unsigned int m_numDestroyedConstraints;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_peakConstraintId;
};
struct hknpContactSolverType
{
	enum Enum {};
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpMotionManager
{
public:
	struct CellData;
	hknpBodyManager* m_bodyManager;
	hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
	hkBool m_motionBufferIsUserOwned;
	hknpMotionId m_firstFreeMotionId;
	hknpMotionId m_firstMarkedMotionId;
	unsigned int m_numAllocatedMotions;
	unsigned int m_numMarkedMotions;
	unsigned int m_peakMotionIndex;
	hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;
	hkBool m_isLocked;
};
class hknpShapeManager
{
public:
	struct MutableShapeInfo;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_mutableShapeInfos;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_freeMutableShapeInfos;
	hkBool m_isAnyShapeMutated;
};
struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
class hkCriticalSection
{
public:
	_RTL_CRITICAL_SECTION m_section;
};
class hknpThreadSafetyCheck
{
public:
	struct State;
	struct State
	{
		unsigned int m_numReaders : 5;
		unsigned int m_numWriters : 3;
		unsigned int m_writerThreadId : 24;
	};
	void acquireWriteAccess();
	void releaseWriteAccess();
	hknpThreadSafetyCheck::State m_state;
	hkCriticalSection m_criticalSection;
	hkBool m_enabled;
};
struct hknpWorldCinfo
{
	enum LeavingBroadPhaseBehavior {};
	enum SimulationType {};
	int m_bodyBufferCapacity;
	hknpBody* m_userBodyBuffer;
	int m_motionBufferCapacity;
	hknpMotion* m_userMotionBuffer;
	int m_constraintBufferCapacity;
	hknpConstraint* m_userConstraintBuffer;
	hkBlockStreamAllocator* m_persistentStreamAllocator;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	int m_numSplitterCells;
	hkVector4f m_gravity;
	hkBool m_enableContactCaching;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hkAabb m_broadPhaseAabb;
	hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
	hkRefPtr<hknpCollisionFilter> m_collisionFilter;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	float m_collisionTolerance;
	float m_relativeCollisionAccuracy;
	hkBool m_enableWeldingForDefaultObjects;
	hkBool m_enableWeldingForCriticalObjects;
	float m_solverTau;
	float m_solverDamp;
	int m_solverIterations;
	int m_solverMicrosteps;
	float m_defaultSolverTimestep;
	float m_maxApproachSpeedForHighQualitySolver;
	hkBool m_enableDeactivation;
	hkBool m_deleteCachesOnDeactivation;
	int m_largeIslandSize;
	hkBool m_enableSolverDynamicScheduling;
	hknpContactSolverType::Enum m_contactSolverType;
	float m_unitScale;
	hkBool m_applyUnitScaleToStaticConstants;
};
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
	unsigned __int64 m_ptrAndInt;
};
struct hkSlot
{
	virtual ~hkSlot();
	hkPtrAndInt<hkSlot,unsigned int,3> m_next;
	void* m_object;
};
struct hkSignal
{
	hkPtrAndInt<hkSlot,unsigned int,3> m_slots;
};
template<> struct hkSignal1<hknpWorld *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkVector4f const &> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraint *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraintManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpSolverData *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpStepInput const &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,bool> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId> : public hkSignal
{
};
struct hknpWorldSignals
{
	struct BodyAddedSignal;
	struct BodyAttachToCompoundSignal;
	struct BodyBufferChangedSignal;
	struct BodyBufferFullSignal;
	struct BodyChangedSignal;
	struct BodyCreatedSignal;
	struct BodyDestroyedSignal;
	struct BodyDetachToCompoundSignal;
	struct BodyRemovedSignal;
	struct BodyShapeSetSignal;
	struct BodySwitchStaticDynamicSignal;
	struct ConstraintBufferChangedSignal;
	struct ConstraintBufferFullSignal;
	struct ConstraintCreatedSignal;
	struct ConstraintDestroyedSignal;
	struct ConstraintDisabledSignal;
	struct ConstraintEnabledSignal;
	struct ImmediateConstraintAddedSignal;
	struct MotionBufferChangedSignal;
	struct MotionBufferFullSignal;
	struct MotionCreatedSignal;
	struct MotionDestroyedSignal;
	struct PostCollideSignal;
	struct PostSolveSignal;
	struct PreCollideSignal;
	struct PreSolveSignal;
	struct StaticBodyMovedSignal;
	struct WorldDestroyedSignal;
	struct WorldShiftedSignal;
	struct WorldDestroyedSignal : public hkSignal1<hknpWorld *>
	{
	};
	struct WorldShiftedSignal : public hkSignal2<hknpWorld *,hkVector4f const &>
	{
	};
	struct BodyBufferFullSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyBufferChangedSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyCreatedSignal : public hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>
	{
	};
	struct BodyAddedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyRemovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyDestroyedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct MotionBufferFullSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionBufferChangedSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionCreatedSignal : public hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId>
	{
	};
	struct MotionDestroyedSignal : public hkSignal2<hknpWorld *,hknpMotionId>
	{
	};
	struct StaticBodyMovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *,hknpBodyId,bool>
	{
	};
	struct BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId>
	{
	};
	struct BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId>
	{
	};
	struct BodyShapeSetSignal : public hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &>
	{
	};
	struct BodyChangedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct ConstraintBufferFullSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintCreatedSignal : public hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDestroyedSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintEnabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDisabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *,hknpConstraint *>
	{
	};
	struct PreCollideSignal : public hkSignal2<hknpWorld *,hknpStepInput const &>
	{
	};
	struct PostCollideSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PreSolveSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PostSolveSignal : public hkSignal1<hknpWorld *>
	{
	};
	hknpWorldSignals::WorldDestroyedSignal m_worldDestroyed;
	hknpWorldSignals::WorldShiftedSignal m_worldShifted;
	hknpWorldSignals::BodyBufferFullSignal m_bodyBufferFull;
	hknpWorldSignals::BodyBufferChangedSignal m_bodyBufferChanged;
	hknpWorldSignals::BodyCreatedSignal m_bodyCreated;
	hknpWorldSignals::BodyAddedSignal m_bodyAdded;
	hknpWorldSignals::BodyRemovedSignal m_bodyRemoved;
	hknpWorldSignals::BodyDestroyedSignal m_bodyDestroyed;
	hknpWorldSignals::MotionBufferFullSignal m_motionBufferFull;
	hknpWorldSignals::MotionBufferChangedSignal m_motionBufferChanged;
	hknpWorldSignals::MotionCreatedSignal m_motionCreated;
	hknpWorldSignals::MotionDestroyedSignal m_motionDestroyed;
	hknpWorldSignals::StaticBodyMovedSignal m_staticBodyMoved;
	hknpWorldSignals::BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
	hknpWorldSignals::BodyAttachToCompoundSignal m_bodyAttached;
	hknpWorldSignals::BodyDetachToCompoundSignal m_bodyDetached;
	hknpWorldSignals::BodyShapeSetSignal m_bodyShapeChanged;
	hknpWorldSignals::BodyChangedSignal m_bodyChanged;
	hknpWorldSignals::ConstraintBufferFullSignal m_constraintBufferFull;
	hknpWorldSignals::ConstraintBufferChangedSignal m_constraintBufferChanged;
	hknpWorldSignals::ConstraintCreatedSignal m_constraintCreated;
	hknpWorldSignals::ConstraintDestroyedSignal m_constraintDestroyed;
	hknpWorldSignals::ConstraintEnabledSignal m_constraintEnabled;
	hknpWorldSignals::ConstraintDisabledSignal m_constraintDisabled;
	hknpWorldSignals::ImmediateConstraintAddedSignal m_immediateConstraintAdded;
	hknpWorldSignals::PreCollideSignal m_preCollide;
	hknpWorldSignals::PostCollideSignal m_postCollide;
	hknpWorldSignals::PreSolveSignal m_preSolve;
	hknpWorldSignals::PostSolveSignal m_postSolve;
};
class hknpWorld : public hkReferencedObject
{
public:
	enum SimulationStage {};
	hkSecondaryCommandDispatcher * setTraceDispatcher(hkSecondaryCommandDispatcher * dispatcher);
	hknpBodyManager m_bodyManager;
	hknpMotionManager m_motionManager;
	hknpConstraintManager m_constraintManager;
	hknpModifierManager* m_modifierManager;
	hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
	hkBlockStreamAllocator* m_stepLocalStreamAllocator;
	hknpSimulation* m_simulation;
	hknpSpaceSplitter* m_spaceSplitter;
	hknpBroadPhase* m_broadPhase;
	hkIntSpaceUtil m_intSpaceUtil;
	hkSimdFloat32 m_collisionTolerance;
	hknpCollisionCacheManager* m_collisionCacheManager;
	hknpCollisionDispatcher* m_collisionDispatcher;
	hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
	hkBool m_contactCachingEnabled;
	hkBlockStream<char> m_lastFrameContactData;
	hknpContactSolverType::Enum m_contactSolverType;
	hknpContactConstraintSolver* m_contactSolver;
	hknpConstraintAtomSolver* m_constraintAtomSolver;
	hknpSolverInfo m_solverInfo;
	hkBool m_enableSolverDynamicScheduling;
	hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities;
	hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities;
	hkBool m_deactivationEnabled;
	hknpDeactivationManager* m_deactivationManager;
	hkBool m_deleteCachesOnDeactivation;
	hknpWorldSignals m_signals;
	hkPrimaryCommandDispatcher* m_commandDispatcher;
	hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
	unsigned __int64 m_userData;
	hkVector4f m_gravity;
	hkRefPtr<hkReferencedObject> m_defaultModifierSet;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkBitField m_dirtyMaterials;
	hkBitField m_dirtyQualities;
	hknpShapeManager m_shapeManager;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	hknpNullShapeTagCodec* m_nullShapeTagCodec;
	hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
	hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
	hkBool m_consistencyChecksEnabled;
	hknpPostCollideTask* m_postCollideTask;
	hknpPostSolveTask* m_postSolveTask;
	hkEnum<hknpWorld::SimulationStage,unsigned int> m_simulationStage;
	hknpSimulationContext* m_simulationContext;
	hknpActionManager* m_actionManager;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hknpThreadSafetyCheck m_threadSafetyCheck;
};
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
	hknpMotionPropertiesId() {}
	explicit hknpMotionPropertiesId(int value) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(value) {}
	hknpMotionPropertiesId(const hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(handle) {}
};
struct hknpMotionIdBaseDiscriminant
{
};
struct hkAabb16
{
	unsigned short m_min[3];
	unsigned short m_key;
	unsigned short m_max[3];
	unsigned short m_key1;
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
	hknpBodyQualityId() {}
	explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
	hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
class hknpBody
{
public:
	enum SpuFlagsEnum {};
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	unsigned int m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	unsigned char m_timAngle;
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	unsigned char m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	unsigned __int64 m_userData;
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	struct BuildSurfaceGeometryConfig;
	struct GetShapeKeysConfig;
	struct MassConfig;
	struct SdfContactPoint;
	struct SdfQuery;
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
struct hknpBodyQualityIdBaseDiscriminant
{
};
struct hknpMotionPropertiesIdBaseDiscriminant
{
};
class hkpConstraintData : public hkReferencedObject
{
public:
	enum ConstraintType {};
	unsigned __int64 m_userData;
};
class hknpConstraint
{
public:
	enum FlagsEnum {};
	hknpBodyId m_bodyIdA;
	hknpBodyId m_bodyIdB;
	hkRefPtr<hkpConstraintData> m_data;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_id;
	hkHandle<unsigned short,65535,hknpImmediateConstraintIdDiscriminant> m_immediateId;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
	hkEnum<hkpConstraintData::ConstraintType,unsigned char> m_type;
	const hkpConstraintAtom* m_atoms;
	unsigned short m_sizeOfAtoms;
	unsigned short m_sizeOfSchemas;
	unsigned char m_numSolverResults;
	unsigned char m_numSolverElemTemps;
	unsigned short m_runtimeSize;
	hkpConstraintRuntime* m_runtime;
	unsigned __int64 m_userData;
};
namespace hkBlockStreamBase {
	class Range
	{
	public:
		hkBlockStreamBase::Block* m_startBlock;
		unsigned short m_startByteLocation;
		unsigned short m_startBlockNumElements;
		int m_numElements;
	};
}
struct hknpBodyCinfo
{
	const hknpShape* m_shape;
	hknpBodyId m_reservedBodyId;
	hknpMotionId m_motionId;
	hknpBodyQualityId m_qualityId;
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	hknpCollisionFlags m_flags;
	float m_collisionLookAheadDistance;
	hkStringPtr m_name;
	unsigned __int64 m_userData;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpMotionCinfo
{
	hknpMotionPropertiesId m_motionPropertiesId;
	hkBool m_enableDeactivation;
	float m_inverseMass;
	float m_massFactor;
	float m_maxLinearAccelerationDistancePerStep;
	float m_maxRotationToPreventTunneling;
	hkVector4f m_inverseInertiaLocal;
	hkVector4f m_centerOfMassWorld;
	hkQuaternionf m_orientation;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
};
class hknpConstraintCinfo
{
public:
	hkRefPtr<hkpConstraintData> m_constraintData;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
};
namespace hkBlockStreamBase {
	class Writer
	{
	public:
		hkBlockStreamBase::Stream* m_blockStream;
		hkBlockStreamBase::Block* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
		hkThreadLocalBlockStreamAllocator* m_tlAllocator;
		hkBool m_finalized;
		int m_accessSize;
	};
}
template<> class hkBlockStream<unsigned char> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
	};
};
namespace hkBlockStreamBase {
	class LinkedRange : public hkBlockStreamBase::Range
	{
	public:
		hkBlockStreamBase::LinkedRange* m_next;
		unsigned char pad_0018[0x8];
	};
}
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
	unsigned char m_solverId;
	unsigned char pad_0021[0xf];
};
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
	hkBlockStreamBase::Range m_tempsRange;
};
class hknpCsAtomJacRange : public hknpCsJacAndTempsRange
{
public:
};
template<> class hknpGrid<hknpCsAtomJacRange>
{
public:
	hkArray<hknpCsAtomJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsAtomJacGrid : public hknpGrid<hknpCsAtomJacRange>
{
public:
};
class hknpCsContactJacWriter : public hkBlockStream<unsigned char>::Writer
{
public:
	struct SolveStateInfo;
	struct SolveStateInfo
	{
		int totalBytes;
		int maxNumPoints;
	};
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
	unsigned char pad_0048[0x8];
};
template<> class hknpGrid<hknpCsContactJacRange>
{
public:
	hkArray<hknpCsContactJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsContactJacGrid : public hknpGrid<hknpCsContactJacRange>
{
public:
};
class hknpSolverData : public hkBaseObject
{
public:
	struct SimpleMaterial;
	struct ThreadData;
	unsigned char pad_0008[0x8];
	hknpCsContactJacGrid m_jacMovingGrid;
	hknpCsContactJacGrid m_jacFixedGrid;
	hknpCsAtomJacGrid m_jacConstraintsGrid;
	hkBlockStream<unsigned char> m_contactSolverTempsStream;
	hkArray<hknpSolverData::ThreadData,hkContainerHeapAllocator> m_threadData;
	hknpSimulationContext* m_simulationContext;
	unsigned char pad_0158[0x8];
};
class hkSecondaryCommandDispatcher : public hkReferencedObject
{
public:
};
struct hkl_WriteCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_WriteCheck(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireWriteAccess(); }
    ~hkl_WriteCheck() { m_check->releaseWriteAccess(); }
};

hkSecondaryCommandDispatcher * hknpWorld::setTraceDispatcher(hkSecondaryCommandDispatcher * dispatcher)
{
    hkl_WriteCheck check(&m_threadSafetyCheck);
    m_traceDispatcher = dispatcher;
    return dispatcher;
}
}   // namespace ns_hknpWorld_setTraceDispatcher
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414c44a0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:2721
namespace ns_hknpWorldEx_preCollide {
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
class hknpThreadSafetyCheck {
    char m_accessState[64];

  public:
    void acquireReadAccess();
    void releaseReadAccess();
    struct ReadAccess {
        hknpThreadSafetyCheck &check;
        explicit ReadAccess(hknpThreadSafetyCheck &owner) : check(owner) { check.acquireReadAccess(); }
        ~ReadAccess() { check.releaseReadAccess(); }
    };
};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
class hknpBody {
  public:
    hkTransformf m_transform;
    enum Flags { VALID_BODY_TYPES = 3 };
    hkFlags<Flags, unsigned> m_flags;
    unsigned m_collisionFilterInfo;
    const class hknpShape *m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned m_broadPhaseId;
    unsigned short m_materialId;
    unsigned char m_qualityId, m_timAngle;
    unsigned short m_maxTimDistance, m_maxContactDistance;
    unsigned m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags, m_shapeSizeDiv16;
    hkHalf m_motionToBodyRotation[4];
    hkUlong m_userData;
};

class hknpBodyManager {
  public:
    struct PropertyBuffer;
    struct ScheduledBodyChange {
        unsigned m_bodyId;
        unsigned short m_flags, m_padding;
        unsigned m_changeIndex;
    };
    class hknpWorld *m_world;
    class hknpMotionManager *m_motionManager;
    hkArray<hknpBody> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16> m_previousAabbs;
    hkArray<hkStringPtr> m_bodyNames;
    hkMap<unsigned short, PropertyBuffer *> m_propertyMap;
    unsigned m_numAllocatedBodies, m_numMarkedBodies, m_peakBodyIndex;
    hkArray<hknpBodyId> m_activeBodyIds;
    hkArray<unsigned char> m_bodyIdToCellIndexMap;
    hkArray<ScheduledBodyChange> m_scheduledBodyChanges;
    hkArray<unsigned> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId> m_bodiesToAddAsActive, m_bodiesToAddAsInactive;
    struct BodyIterator {
        const hknpBodyManager &manager;
        int index;
        explicit BodyIterator(const hknpBodyManager &owner) : manager(owner), index(0) { next(); }
        void next() {
            while (++index <= int(manager.m_peakBodyIndex))
                if (manager.m_bodies[index].m_flags.anyIsSet(hknpBody::VALID_BODY_TYPES))
                    return;
            index = -1;
        }
    };
    int freeDestroyedBodyIds();
};

extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[], str_lt[];
class hkMonitorStream {
  public:
    struct TimerCommand {
        const char *command;
        unsigned ticks;
    };
    struct TimerListCommand : TimerCommand {
        const char *first;
    };
    hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
    __forceinline char *getEnd() { return m_end.val(); }
    void timer(char *limit, const char *name) {
        if (getEnd() < limit) {
            TimerCommand *command = reinterpret_cast<TimerCommand *>(getEnd());
            command->command = name;
            command->ticks = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(command + 1);
        }
    }
    void beginList(char *limit, const char *name, const char *first) {
        if (getEnd() < limit) {
            TimerListCommand *command = reinterpret_cast<TimerListCommand *>(getEnd());
            command->command = name;
            command->first = first;
            command->ticks = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(command + 1);
        }
    }
};
class hkBitField {
    hkArray<unsigned> m_words;
    int m_numBits;

  public:
    bool anyIsSet() const {
        int last = m_numBits - 1;
        int mask = static_cast<int>((~(~0u << (last & 31)) << 1) | 1u);
        for (int i = m_words.getSize() - 1; i >= 0; --i, mask = -1) {
            if (m_words[i] & mask)
                return true;
        }
        return false;
    }
    bool get(hkLong index) const { return (m_words.begin()[index >> 5] >> (int(index) & 31)) & 1; }
    void clearAll() { hkString::memSet4(m_words.begin(), 0, m_words.getSize()); }
};
class hknpMotionManager {
    char m_storage[0x48];

  public:
    int deleteMarkedMotions();
};
class hknpConstraintManager {
    char m_storage[0x30];

  public:
    int freeDestroyedConstraintIds();
};
class hknpShapeManager {
    char m_storage[32];

  public:
    hkBool m_anyShapeMutated;
    void processMutatedShapes(hknpWorld *);
};
class hkBlockStreamAllocator;
struct hknpStepInput {
    float m_deltaTime;
    hkBlockStreamAllocator *m_scratchBlockStreamAllocator;
};
class hknpSimulationThreadContext {
    char m_storage[0x3e0];

  public:
    hknpSimulationThreadContext();
};
class hkTaskGraph;
class hknpSimulationContext {
  public:
    hkTaskGraph* m_taskGraph;
    int m_numCpuThreads, m_numSpuThreads;
    hknpSimulationThreadContext m_threadContexts[12];
    hkArray<void *> m_commandGrid;
    struct CommandStream {
        char state[32];
        hkInplaceArrayAligned16<void *, 24> m_blocks;
    } m_deferredCommandStream;
    char m_deferredCommandStreamAllocator[16];
    static void *operator new(size_t size) throw() {
        return hkMemoryRouter::getInstance().heap().blockAlloc(int(size));
    }
    static void operator delete(void *) throw();
    void init(hknpWorld *, const hknpStepInput &, hkBlockStreamAllocator *);
};
class hknpDeactivationManager {
  public:
    void activateMarkedIslands(bool);
};
// The signal takes the address of its subscription list as its first argument.
extern void hkSignal2_hknpWorld_hknpStepInput_fire_2(void *, hknpWorld *, const hknpStepInput &);
// The call passes the embedded solver settings as its first argument.
extern void hknpSolverInfo_setStepInfo(hknpSolverInfo *, const hkVector4f &, float, float, int, int);
class hknpWorld : public hkReferencedObject {
  public:
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    char m_dispatchers[16];
    hkBlockStreamAllocator *m_stepLocalStreamAllocator;
    char m_broadPhaseState[0x78];
    hkSimdFloat32 m_collisionTolerance;
    char m_solverState[0x140];
    hknpSolverInfo m_solverInfo;
    char m_solverBuffers[0x30];
    hknpDeactivationManager *m_deactivationManager;
    char m_signalsBeforePreCollide[0xd0];
    hkUlong m_preCollideSignal;
    char m_signalsAfterPreCollide[0x30];
    hkVector4f m_gravity;
    char m_libraries[0x20];
    hkBitField m_dirtyMaterials, m_dirtyQualities;
    hknpShapeManager m_shapeManager;
    char m_shapeAndEventState[0x670 - 0x610 - sizeof(hknpShapeManager)];
    enum SimulationStage { IDLE = 1, PRE_COLLIDE = 2, COLLIDE = 4, POST_SOLVE = 64 };
    hkEnum<SimulationStage, unsigned> m_simulationStage;
    hknpSimulationContext *m_simulationContext;
    char m_actionState[0x10];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    enum RebuildMassPropertiesMode { REBUILD_NOW };
    void rebuildBodyCollisionCaches(hknpBodyId);
    void rebuildMotionMassProperties(hknpMotionId, RebuildMassPropertiesMode);
    __forceinline const hknpBody &getBody(int index) {
        hknpThreadSafetyCheck::ReadAccess read(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[index];
    }
    void commitAddBodies();
};
static_assert(sizeof(hknpWorld) == 1744, "world layout");
class hknpWorldEx : public hknpWorld {
  public:
    void preCollide(const hknpStepInput &stepInput);
};
// src: PC_PDB_2019 0x1414c44a0
void hknpWorldEx::preCollide(const hknpStepInput &stepInput) {
    if (m_simulationStage != IDLE && m_simulationStage != POST_SOLVE)
        return;
    hkMonitorStream &monitor = *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    char *limit = monitor.m_capacityMinus16.val();
    monitor.beginList(limit, "LtPreCollide", "StMaintenance");
    const auto &changes = m_bodyManager.m_scheduledBodyChanges;
    if (m_dirtyMaterials.anyIsSet() || m_dirtyQualities.anyIsSet()) {
        monitor.timer(limit, "TtRebuildCachesOfDirtyMaterialsOrQualities");
        for (hknpBodyManager::BodyIterator it(m_bodyManager); it.index != -1; it.next()) {
            const hknpBody &body = it.manager.m_bodies[it.index];
            if (body.m_broadPhaseId + 1 &&
                (m_dirtyMaterials.get(body.m_materialId) || m_dirtyQualities.get(body.m_qualityId)))
                rebuildBodyCollisionCaches(body.m_id);
        }
        m_dirtyMaterials.clearAll();
        m_dirtyQualities.clearAll();
        limit = monitor.m_capacityMinus16.val();
        monitor.timer(limit, str_Et);
    }
    if (m_shapeManager.m_anyShapeMutated) {
        monitor.timer(limit, "TtUpdateCachesOfMutatedShapes");
        m_shapeManager.processMutatedShapes(this);
        limit = monitor.m_capacityMinus16.val();
        monitor.timer(limit, str_Et);
    }
    if (changes.getSize()) {
        monitor.timer(limit, "TtRebuildMotionMassProperties");
        int count = changes.getSize();
        for (int i = 0; i < count; ++i) {
            unsigned short flags = changes[i].m_flags;
            if (flags & 16)
                continue;
            int index = changes[i].m_bodyId;
            if (flags & 8) {
                rebuildMotionMassProperties(getBody(index).m_motionId, REBUILD_NOW);
            }
        }
        limit = monitor.m_capacityMinus16.val();
        monitor.timer(limit, str_Et);
    }
    m_bodyManager.freeDestroyedBodyIds();
    m_motionManager.deleteMarkedMotions();
    m_constraintManager.freeDestroyedConstraintIds();
    monitor.timer(monitor.m_capacityMinus16.val(), "StAddBodies");
    commitAddBodies();
    if (m_preCollideSignal & ~hkUlong(3)) {
        monitor.timer(monitor.m_capacityMinus16.val(), "StPreCollideSignal");
        hkSignal2_hknpWorld_hknpStepInput_fire_2(&m_preCollideSignal, this, stepInput);
    }
    m_threadSafetyCheck.acquireReadAccess();
    m_threadSafetyCheck.releaseReadAccess();
    m_simulationStage = PRE_COLLIDE;
    m_stepLocalStreamAllocator = stepInput.m_scratchBlockStreamAllocator;
    hknpSolverInfo_setStepInfo(&m_solverInfo, m_gravity, m_collisionTolerance.getReal(), stepInput.m_deltaTime,
                  m_solverInfo.m_numSteps, m_solverInfo.m_numMicroSteps);
    monitor.timer(monitor.m_capacityMinus16.val(), "StCreateSimulationContext");
    m_simulationContext = new hknpSimulationContext;
    m_simulationContext->init(this, stepInput, m_stepLocalStreamAllocator);
    m_deactivationManager->activateMarkedIslands(true);
    m_simulationStage = COLLIDE;
    monitor.timer(monitor.m_capacityMinus16.val(), str_lt);
}
}   // namespace ns_hknpWorldEx_preCollide

// @f4 0x1414cce00
namespace ns_hkTaskGraph_dtor {
// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// hkContainerHeapAllocator::s_alloc
class hkContainerHeapAllocatorImpl : public hkMemoryAllocator
{
public:
    virtual ~hkContainerHeapAllocatorImpl();
};
extern hkContainerHeapAllocatorImpl hkContainerHeapAllocator_s_alloc;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject() const;  // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable long m_countAndSize;  // 08
        struct
        {
            short m_referenceCount;            // 08
            unsigned short m_memSizeAndFlags;  // 0a
        };
    };
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// src: Havok (hkArrayUtil::destruct)
namespace hkArrayUtil
{
    template <class T>
    __forceinline void destruct(T* t, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            t[i].~T();
    }
}

// src: Havok (hkArray layout and flags)
template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    __forceinline ~hkArray() { clearAndDeallocate(); }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    __forceinline void releaseMemory()
    {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    }

    __forceinline void clearAndDeallocate()
    {
        clear();
        releaseMemory();
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkTask : public hkReferencedObject
{
};

// src: PC_PDB_2019 (class hkTaskGraph, 32 bytes)
class hkTaskGraph
{
public:
    // src: Havok (hkTaskGraph::TaskInfo, 16 bytes)
    struct TaskInfo
    {
        hkRefPtr<hkTask> m_task;   // 00
        int m_multiplicity;        // 08
        int m_numParents;          // 0c
    };

    // src: Havok (hkTaskGraph::Dependency: parent and child task ids)
    struct Dependency
    {
        unsigned short m_parentId;
        unsigned short m_childId;
    };

    ~hkTaskGraph();

    hkArray<TaskInfo, hkContainerHeapAllocator> m_tasks;            // 00
    hkArray<Dependency, hkContainerHeapAllocator> m_dependencies;   // 10
};

// src: PC_PDB_2019 0x1414cce00
hkTaskGraph::~hkTaskGraph()
{
}
}   // namespace ns_hkTaskGraph_dtor

// @f4 0x1414d4200  Havok/physics/physics/dynamics/world/hknpWorld.inl:256
namespace ns_hknpWorld_getMotionCinfo {
struct hknpMotionId {
    uint32_t m_value;
};

struct hknpMotionCinfo;

struct hknpMotionManager {
    void getMotionCinfo(hknpMotionId motionId, hknpMotionCinfo& motionCinfoOut) const;
};

struct hknpWorldReadLock {
    hknpThreadSafetyCheck* m_check;
    explicit hknpWorldReadLock(hknpThreadSafetyCheck* check) : m_check(check) {
        m_check->acquireReadAccess();
    }
    ~hknpWorldReadLock() {
        m_check->releaseReadAccess();
    }
};

class hknpWorld {
public:
    uint8_t pad_00[0xd8];
    hknpMotionManager m_motionManager;
    uint8_t pad_d9[0x690 - 0xd8 - sizeof(hknpMotionManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    void getMotionCinfo(hknpMotionId motionId, hknpMotionCinfo& motionCinfoOut) const;
};

// src: PC_PDB_2019 0x1414d4200
void hknpWorld::getMotionCinfo(hknpMotionId motionId, hknpMotionCinfo& motionCinfoOut) const {
    hknpWorldReadLock lock(&m_threadSafetyCheck);
    m_motionManager.getMotionCinfo(motionId, motionCinfoOut);
}
}   // namespace ns_hknpWorld_getMotionCinfo
