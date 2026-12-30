// Functions of bshavok/bhkCharProxyController in the original source (src: PDB 1.10.155).
#define BSTALIGNEDHEAPARRAYALLOCATOR_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkCharProxyController
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "BSTArray.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include "BSTEventSource.h"
#include "BSReadWriteLock.h"
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include <cstddef>
#include <new>
#include "shared/hknpSparseCompactMap.h"
#include "shared/hkSlot.h"
#include "shared/hkPtrAndInt.h"
#include "shared/hkSignal.h"
#include "shared/hkBitFieldStorage.h"
#include "types/_RTL_CRITICAL_SECTION.h"
#include "types/BSBound.h"
#include "types/hkCriticalSection.h"

// @f4 0x141dc2eb0  bshavok/bhkCharProxyController.cpp:433
#pragma push_macro("BSTALIGNEDHEAPARRAYALLOCATOR_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_bhkCharProxyController_processConstraintsCallback {
// The callback and its arguments have their symbol names. Of the locals, quadStiltSphereTop1,
// quadStiltSphereTop2, instancesOut, tempSupportNormal, tempContact, cmd and charRBContact
// have symbol names. Other local names are ours. MemoryContext, ReadAccess, AlignedArray, the helper
// names, unkNN fields, unresolvedSlot methods and the parameter names of the virtual methods are ours.
// All other class fields have their symbol names. Large classes stop after the last member used here.
// Q14: Use the local mask table and inline the array, vector, access and flag operations.
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkCharProxyController
#define HKMASKALIGN_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTALIGNEDHEAPARRAYALLOCATOR_SPECIAL_MEMBERS

// Thread-local memory context id (.tls + 0x9c0).
extern __declspec(thread) unsigned int etMemContextS;
struct MemoryContext {
    unsigned int previous;
    explicit MemoryContext(unsigned int context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
};

extern const hkVector4f bhkCharacterController_UpVecSC;   // default support normal
extern const hkVector4f g_vectorfConstants_43_m128_f32_0;   // g_vectorfConstants[HK_QUADREAL_1100]
// Q14: Read the up vector, 1.0f and -0.003f at their uses so the loop keeps only its shared scalars.
extern const hkVector4f xmm_000000003f8000000000000000000000;
extern const float real_3f800000;
extern const float real_bb449ba6;
extern const float bhkCharacterController_fMoveLimitMass;        // lightest body mass that still supports a character

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        this->m_data = hkAllocateStack<T>(capacity);
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray() {
        if (!wasReallocated())
            this->m_size = 0;
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }
    __forceinline hkBool32 wasReallocated() const { return m_localMemory != this->m_data; }

    T* m_localMemory;
    int m_initialCapacity;
};

class hkContactPoint {
public:
    __forceinline hkContactPoint() {}
    // Q14: Transfer both vectors through aligned loads and stores to keep the contact and layer in their original registers.
    __forceinline hkContactPoint(const hkVector4f& position, const hkVector4f& normal) {
        hkVector4f p;
        p.load<4>(&position(0));
        p.store<4>(&m_position(0));
        hkVector4f n;
        n.load<4>(&normal(0));
        n.store<4>(&m_separatingNormal(0));
    }
    hkVector4f m_position;
    hkVector4f m_separatingNormal;

    // Position pushed out along the normal by the distance, normal reversed.
    // Q14: Broadcast distance with the scalar constructor and keep the packed normal separate from the source.
    __forceinline void setFlipped(const hkVector4f& position, const hkVector4f& normal, float distance) {
        hkVector4f normalAndDistance;
        normalAndDistance.setXYZ_W(normal, hkSimdFloat32(distance));
        m_position.setAddMul(position, normalAndDistance, normalAndDistance.getComponent<3>());
        m_separatingNormal.setNeg<3>(normalAndDistance);
    }
};

typedef hkHandle<short, 0x7fff, struct hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

struct hknpShapeInstance {
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    // The shape instance reserves these bytes. Its free list marks an unused slot in byte four.
    hkUint8 m_padding[30];
};


class hknpCompositeShape : public hknpShape {
public:
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;
};

class hknpCompoundShape : public hknpCompositeShape {
public:
    hkArray<hknpShapeInstance, hkContainerHeapAllocator> m_instances;

    __forceinline hkBool32 isAllocated(hknpShapeInstanceId id) const { return m_instances[id.value()].m_padding[4] == 0; }
    __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_instances[id.value()]; }
    __forceinline void getAllInstanceIds(hkArray<hknpShapeInstanceId, hkContainerHeapAllocator>& instancesOut) const {
        const int capacity = m_instances.getSize();
        instancesOut.reserve(capacity);
        for (int i = 0; i < capacity; ++i) {
            hknpShapeInstanceId id(i);
            if (isAllocated(id))
                instancesOut.pushBackUnchecked(id);
        }
    }
};

static __forceinline hkSimdFloat32 GetMass(const hknpMotion& motion) {
    hkVector4f inverseInertia;
    inverseInertia.load<4>(motion.m_inverseInertia);
    hkSimdFloat32 mass;
    mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(inverseInertia.getComponent<3>());
    return mass;
}


class hknpThreadSafetyCheck {
public:
    struct State {
        unsigned int m_numReaders : 5;
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    void acquireReadAccess();
    void releaseReadAccess();

    State m_state;
    hkCriticalSection m_criticalSection;
    hkBool m_enabled;
};

class hkIntSpaceUtil {
public:
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

template <> class hkBlockStream<char> : public hkBlockStreamBase::Stream {};


class hkBitField {
public:
    hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > m_storage;
};

class hknpBodyManager {
public:
    struct PropertyBuffer;
    enum ScheduledBodyFlagsEnum : int;
    struct ScheduledBodyChange {
        hknpBodyId m_bodyId;
        hkFlags<ScheduledBodyFlagsEnum, hkUint16> m_scheduledBodyFlags;
        hkUint32 m_pendingAddIndex;
    };
    hknpWorld* m_world;
    class hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_bodyNames;
    hkMap<hkUint16, PropertyBuffer*, hkMapOperations<hkUint16>, hkContainerHeapAllocator> m_propertyMap;
    hkUint32 m_numAllocatedBodies;
    hkUint32 m_numMarkedBodies;
    hkUint32 m_peakBodyIndex;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_activeBodyIds;
    hkArray<hkUint8, hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
    hkArray<ScheduledBodyChange, hkContainerHeapAllocator> m_scheduledBodyChanges;
    hkArray<hkUint32, hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsActive;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};

class hknpMotionManager {
public:
    struct CellData {
        hkArray<hknpMotionId, hkContainerHeapAllocator> m_solverIdToMotionId;
    };
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    hkUint32 m_numAllocatedMotions;
    hkUint32 m_numMarkedMotions;
    hkUint32 m_peakMotionIndex;
    hkArray<CellData, hkContainerHeapAllocator> m_activeMotionGrid;
    hkBool m_isLocked;
};

typedef hkHandle<unsigned int, 0x7fffffff, struct hknpConstraintIdDiscriminant> hknpConstraintId;
class hknpConstraintManager {
public:
    hknpWorld* m_world;
    class hknpConstraint* m_constraintBuffer;
    hkUint32 m_capacity;
    hkBool m_constraintBufferIsUserOwned;
    hknpConstraintId m_firstDestroyedConstraintId;
    hknpConstraintId m_firstFreeConstraintId;
    hkUint32 m_numAllocatedConstraints;
    hkUint32 m_numDestroyedConstraints;
    hknpConstraintId m_peakConstraintId;
};

struct hknpWorldSignals {
    hkSignal m_worldDestroyed;
    hkSignal m_worldShifted;
    hkSignal m_bodyBufferFull;
    hkSignal m_bodyBufferChanged;
    hkSignal m_bodyCreated;
    hkSignal m_bodyAdded;
    hkSignal m_bodyRemoved;
    hkSignal m_bodyDestroyed;
    hkSignal m_motionBufferFull;
    hkSignal m_motionBufferChanged;
    hkSignal m_motionCreated;
    hkSignal m_motionDestroyed;
    hkSignal m_staticBodyMoved;
    hkSignal m_bodySwitchStaticDynamic;
    hkSignal m_bodyAttached;
    hkSignal m_bodyDetached;
    hkSignal m_bodyShapeChanged;
    hkSignal m_bodyChanged;
    hkSignal m_constraintBufferFull;
    hkSignal m_constraintBufferChanged;
    hkSignal m_constraintCreated;
    hkSignal m_constraintDestroyed;
    hkSignal m_constraintEnabled;
    hkSignal m_constraintDisabled;
    hkSignal m_immediateConstraintAdded;
    hkSignal m_preCollide;
    hkSignal m_postCollide;
    hkSignal m_preSolve;
    hkSignal m_postSolve;
};

class hknpShapeManager {
public:
    struct MutableShapeInfo;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_mutableShapeInfos;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_freeMutableShapeInfos;
    hkBool m_isAnyShapeMutated;
};

struct hknpWorldCinfo {
    enum SimulationType : int;
    enum LeavingBroadPhaseBehavior : int;
};

class hknpWorld : public hkReferencedObject {
public:
    enum SimulationStage : int;
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    class hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    class hknpSimulation* m_simulation;
    class hknpSpaceSplitter* m_spaceSplitter;
    class hknpBroadPhase* m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    class hknpCollisionCacheManager* m_collisionCacheManager;
    class hknpCollisionDispatcher* m_collisionDispatcher;
    class hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    hkBlockStream<char> m_lastFrameContactData;
    hknpContactSolverType::Enum m_contactSolverType;
    class hknpContactConstraintSolver* m_contactSolver;
    class hknpConstraintAtomSolver* m_constraintAtomSolver;
    hknpSolverInfo m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<class hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;
    hkArray<class hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    class hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    hknpWorldSignals m_signals;
    class hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<class hkSecondaryCommandDispatcher> m_traceDispatcher;
    hkUint64 m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<class hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<class hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<class hknpBodyQualityLibrary> m_qualityLibrary;
    hkBitField m_dirtyMaterials;
    hkBitField m_dirtyQualities;
    hknpShapeManager m_shapeManager;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    class hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<class hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<class hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    class hknpPostCollideTask* m_postCollideTask;
    class hknpPostSolveTask* m_postSolveTask;
    hkEnum<SimulationStage, hkUint32> m_simulationStage;
    class hknpSimulationContext* m_simulationContext;
    class hknpActionManager* m_actionManager;
    hkEnum<hknpWorldCinfo::SimulationType, hkUint8> m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior, hkUint8> m_leavingBroadPhaseBehavior;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    // Q14: Use a scoped reference for both world lookups so they share the access check.
    struct ReadAccess {
        hknpThreadSafetyCheck& check;
        explicit ReadAccess(hknpThreadSafetyCheck& c) : check(c) { check.acquireReadAccess(); }
        ~ReadAccess() { check.releaseReadAccess(); }
    };
    __forceinline const hknpBody& getBody(hknpBodyId id) const {
        ReadAccess access(m_threadSafetyCheck);
        const hknpBody& body = m_bodyManager.m_bodies[static_cast<int>(id.value())];
        return body;
    }
    __forceinline const hknpMotion& getMotion(hknpMotionId id) const {
        ReadAccess access(m_threadSafetyCheck);
        const hknpMotion& motion = m_motionManager.m_motions[static_cast<int>(id.value())];
        return motion;
    }
};

class hknpBSWorld : public hknpWorld {};

class NiObject : public NiRefObject {
public:
    virtual const class NiRTTI* GetRTTI() const;
    virtual const class NiNode* IsNode() const;
    virtual class NiNode* IsNode();
    virtual class NiSwitchNode* IsSwitchNode();
    virtual class BSFadeNode* IsFadeNode();
    virtual class BSMultiBoundNode* IsMultiBoundNode();
    virtual class BSGeometry* IsGeometry();
    virtual class NiTriStrips* IsTriStrips();
    virtual class BSTriShape* IsTriShape();
    virtual class BSDynamicTriShape* IsDynamicTriShape();
    virtual class BSSegmentedTriShape* IsSegmentedTriShape();
    virtual class BSSubIndexTriShape* IsSubIndexTriShape();
    virtual class NiGeometry* IsNiGeometry();
    virtual class NiTriBasedGeom* IsNiTriBasedGeom();
    virtual class NiTriShape* IsNiTriShape();
    virtual class NiParticles* IsParticlesGeom();
    virtual class NiParticleSystem* IsParticleSystem();
    virtual class BSLines* IsLinesGeom();
    virtual class NiLight* IsLight();
    virtual class bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual class bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual class bhkRigidBody* IsBhkRigidBody() const;
    virtual class bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual class bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(class NiCloningProcess& arCloning);
    virtual void LoadBinary(class NiStream& arStream);
    virtual void LinkObject(class NiStream& arStream);
    virtual bool RegisterStreamables(class NiStream& arStream);
    virtual void SaveBinary(class NiStream& arStream);
    virtual bool IsEqual(NiObject* apObject);
    virtual void ProcessClone(class NiCloningProcess& arCloning);
    virtual unsigned int GetBlockAllocationSize() const;
    virtual void PostLinkObject(class NiStream& arStream);
    virtual const class NiRTTI* GetStreamableRTTI() const;
    virtual void SetGroup(class NiObjectGroup* apGroup);
    virtual class NiObjectGroup* GetGroup() const;
    virtual class NiControllerManager* IsNiControllerManager();
};

class bhkWorld : public NiObject {
public:
    hkRefPtr<class hkTaskQueue> spTaskQueue;
    BSTArray<class bhkIWorldStepListener*, BSTArrayHeapAllocator> StepListenerA;
    hkRefPtr<class hkbnpPhysicsInterface> spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock;
    BSReadWriteLock CharRigidBodyManagerLock;
    BSReadWriteLock StepListenerALock;
    hkVector4f Origin;
    hkRefPtr<hknpBSWorld> spWorldNP;
};

class hknpCharacterProxy : public hkReferencedObject {
public:
    struct Contact {
        hkVector4f m_position;
        hkVector4f m_normal;
        float m_distance;
        float m_fraction;
        hknpBodyId m_bodyB;
        hkUint32 m_shapeKeyB;
        hkUint32 m_shapeKeyA;
        hkUint32 m_collisionFilterInfoB;
        hkDebugOnlyMember<hkBool> m_debugWasBodyBRemoved;
    };
    hkArray<Contact, hkContainerHeapAllocator> m_manifold;
    const hknpShape* m_shape;
    hkUint64 m_userData;
    hknpBodyId m_bodyId;
    hkUint32 m_collisionFilterInfo;
    hknpWorld* m_world;
    hkTransformf m_transform;
};

class hknpCharacterRigidBody {
public:
    enum ContactType : int;
    struct ContactPointInfo {
        // Only the two shape keys get defaults here. The callback supplies the point and body id.
        __forceinline ContactPointInfo() : m_characterShapeKey(0xffffffff), m_otherBodyShapeKey(0xffffffff) {}
        hkContactPoint m_contactPoint;
        hknpBodyId m_otherBodyId;
        float m_stickyFactor;
        hkUint32 m_characterShapeKey;
        hkUint32 m_otherBodyShapeKey;
        hkEnum<ContactType, hkUint8> m_contactType;
        hkDebugOnlyMember<hkBool> m_debugWasOtherBodyRemoved;
    };
};

struct hkSurfaceConstraintInfo {
    hkVector4f m_plane;
    hkVector4f m_velocity;
    float m_staticFriction;
    float m_extraUpStaticFriction;
    float m_extraDownStaticFriction;
    float m_dynamicFriction;
    int m_priority;
};

struct hkSimplexSolverInput {
    hkVector4f m_position;
    hkVector4f m_velocity;
    hkVector4f m_maxSurfaceVelocity;
    hkVector4f m_upVector;
    float m_deltaTime;
    float m_minDeltaTime;
    hkSurfaceConstraintInfo* m_constraints;
    int m_numConstraints;
};

class hknpCharacterState {
public:
    enum hknpCharacterStateType : int;
};

class hknpCharacterContext : public hkReferencedObject {
public:
    enum CharacterType : int;
    hknpCharacterState::hknpCharacterStateType getState() const;
    CharacterType m_characterType;
    const class hknpCharacterStateManager* m_stateManager;
    hknpCharacterState::hknpCharacterStateType m_currentState;
    hknpCharacterState::hknpCharacterStateType m_previousState;
    hkBool m_filterEnable;
    float m_maxLinearAcceleration;
    float m_maxLinearSpeed;
    float m_gain;
    hkVector4f m_previousSurfaceVelocity;
    int m_numUpdatesInCurrentState;
};

struct hknpCharacterSurfaceInfo {
    enum SupportedState : int;
    hkBool m_isSurfaceDynamic;
    hkEnum<SupportedState, hkUint8> m_supportedState;
    float m_surfaceDistanceExcess;
    hkVector4f m_surfaceNormal;
    hkVector4f m_surfaceVelocity;
};

class hkStepInfo {
public:
    hkPadSpu<float> m_startTime;
    hkPadSpu<float> m_endTime;
    hkPadSpu<float> m_deltaTime;
    hkPadSpu<float> m_invDeltaTime;
};


template <class T0, class T1> struct BSTDefaultScatterTable;
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap {
public:
    struct Entry {
        T0 Key;
        T1 Value;
        Entry* pNext;
    };
    // The symbols list only empty base classes at 0x0, 0x8 and 0x20.
    void* unk00;
    unsigned int unk08;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    void* unk20;
    Entry* pTable;
};

class bhkNPCollisionObject : public NiObject {
public:
    virtual void unresolvedSlot39();
    virtual void SetSceneGraphObject(class NiAVObject* apObject);
    virtual void UpdateWorldData(class NiUpdateData& arData);
    virtual void unresolvedSlot42();
    virtual void Convert(unsigned int auiType, void* apData);
    virtual void LockMotionImpl();
    virtual void CreateInstance(bhkWorld& arWorld);
    virtual void AddToWorld(bhkWorld& arWorld);
    virtual void RemoveFromWorld();
    virtual bool SetCollisionFilterInfo(class CFilter aFilter);

    static bhkNPCollisionObject* Getbhk(const hknpBSWorld* apWorld, const hknpBodyId& aBodyId);

    class NiAVObject* m_pkSceneObject;
    unsigned short m_uFlags;
    NiPointer<class bhkPhysicsSystem> spSystem;
    unsigned int uiSystemBodyIdx;
};
class bhkCharacterController;

class bhkNonSupportContactEvent {
public:
    __forceinline bhkNonSupportContactEvent(const hkVector4f& arContactPoint, const hknpBodyId& aObstacleId, const hknpBSWorld* apWorld)
        : m_contactPoint(arContactPoint), m_obstacleId(aObstacleId), m_pWorld(apWorld) {}
    hkVector4f m_contactPoint;
    hknpBodyId m_obstacleId;
    const hknpBSWorld* m_pWorld;
};

class bhkICharOrientationController {
public:
    virtual ~bhkICharOrientationController();
    virtual void orientationSlot1();
    virtual void orientationSlot2();
    virtual void OnSupportContact(const hknpCharacterProxy::Contact& arContact);
};

class bhkCharacterCollisionHandler {
public:
    virtual ~bhkCharacterCollisionHandler();
    virtual void OnCharacterBumped(bhkCharacterController* apController, bhkCharacterController* apOther);
};
extern bhkCharacterCollisionHandler* BSTSingletonExplicit_pInstanceS_bhkCharacterCollisionHandler;

class bhkCharProxyManager {
public:
    struct HandleBumpedCharacterCmd {
        hkContactPoint ContactPoint;
        bhkCharacterController* pMyController;
        bhkCharacterController* pOtherController;
    };
    struct AddDynamicBodyContactCmd {
        hknpCharacterRigidBody::ContactPointInfo ContactPoint;
        class bhkCharRigidBodyController* pOtherController;
    };
    // Q14: Scope the allocator to the reservation and construct the command in the resulting slot.
    template <class T>
    class AlignedArray : public BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator, public BSTArrayBase {
    public:
        __forceinline unsigned int Add(const T& arItem) {
            unsigned int index;
            {
                BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(this);
                index = AddUninitialized(functor, iAllocSize, sizeof(T));
            }
            if (index != 0xffffffff)
                new (static_cast<T*>(pBuffer) + index) T(arItem);
            return index;
        }
    };
    struct ThreadLocalCharRBDeferredCmds {
        AlignedArray<HandleBumpedCharacterCmd> HandleBumpedCharacterCmdA;
        AlignedArray<AddDynamicBodyContactCmd> AddDynamicBodyContactCmdA;
    };
};

// The shared headers omit these two template instances of array Add and event Notify.
extern unsigned int BSTArray_Add_bhkCharProxyManager_HandleBumpedCharacterCmd(void* self, const bhkCharProxyManager::HandleBumpedCharacterCmd& aValue);
extern void BSTEventSource_bhkNonSupportContactEvent_Notify(void* self, const bhkNonSupportContactEvent& arEvent);

class bhkCharacterController : public bhkNPCollisionObject,
                               public BSTEventSource<class bhkCharacterMoveFinishEvent>,
                               public BSTEventSource<bhkNonSupportContactEvent>,
                               public BSTEventSource<class bhkCharacterStateChangeEvent> {
public:
    enum SHAPE_TYPES : int;
    enum CHARACTER_SIZE : int;

    virtual float GetKeepDistanceImpl() const;
    virtual void InitPhysicsSystemImpl(const class bhkCharacterControllerCinfo& arInfo);
    virtual void GetPositionImpl(hkVector4f& arPosition, bool abCenter) const;
    virtual void SetPositionImpl(const hkVector4f& arPosition, bool abCenter, bool abForce);
    virtual void GetPredictedPositionImpl(hkVector4f& arPosition, bool abCenter) const;
    virtual void ClearPreviousStepCachedDataImpl();
    virtual void GetTransformImpl(hkTransformf& arTransform) const;
    virtual void SetTransformImpl(const hkTransformf& arTransform);
    virtual void GetLinearVelocityImpl(hkVector4f& arVelocity) const;
    virtual void SetLinearVelocityImpl(const hkVector4f& arVelocity);
    virtual bool CheckPenetrationImpl();
    virtual bool IntegrateStepImpl(BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>* apObjects);
    virtual void FinishMoveImpl(const struct MoveData& arData);
    virtual void CheckSupportImpl();
    virtual void SetWorldImpl(bhkWorld* apWorld);
    virtual bhkWorld* GetWorldImpl() const;
    virtual hknpBodyId GetBodyIdImpl() const;

    hkVector4f ForwardVec;
    hkStepInfo StepInfo;
    hkVector4f OutVelocity;
    hkVector4f InitialVelocity;
    hkVector4f VelocityMod;
    hkVector4f Direction;
    hkVector4f RotCenter;
    hkVector4f PushDelta;
    hkVector4f FakeSupportStart;
    hkVector4f hkUp;
    hkVector4f hkSupportNorm;
    BSBound CollisionBound;
    BSBound BumperCollisionBound;
    NiPoint3 CachedLinearVelocity;
    NiPoint3 RemainderDeltaWS;
    bhkICharOrientationController* pOrientationCtrl;
    hknpCharacterSurfaceInfo SurfaceInfo;
    hknpCharacterContext Context;
    unsigned int iFlags;
    hknpCharacterState::hknpCharacterStateType eWantState;
    float fVelocityTime;
    float fRotMod;
    float fRotModTime;
    float fCalculatePitchTimer;
    float fAcrobatics;
    float fCenter;
    float fWaterHeight;
    float fJumpHeight;
    float fFallStartHeight;
    float fFallTime;
    float fGravity;
    float fPitchAngle;
    float fRollAngle;
    float fPitchMult;
    float fScale;
    float fSwimFloatHeight;
    float fActorHeight;
    float fSpeedPct;
    unsigned int iPushCount;
    SHAPE_TYPES eShapeType;
    SHAPE_TYPES eSizedShapeType;
    hkRefPtr<hknpShape> spShapes[2];
    float fRadius;
    float fHeight;
    float fDestRadius;
    float fLODDistance;
    CHARACTER_SIZE eSize;
    unsigned int iPriority;
    int iSupportCount;
    NiPointer<bhkNPCollisionObject> spSupportBody;
    float fBumpedForce;
    NiPointer<bhkNPCollisionObject> spBumpedBody;
    NiPointer<bhkNPCollisionObject> spBumpedCharCollisionObject;
    BSTHashMap<unsigned int, float, BSTDefaultScatterTable> BumpedBodyIdExpirationM;
    void* pUserData;
    BSTHashMap<bhkNPCollisionObject*, struct DamageImpactData*, BSTDefaultScatterTable> DamageImpacts;
    float fMaxSlope;
    unsigned int eSupportMaterial;
    unsigned int eSupportLayer;
    float fStepHeight;
    float StepHeightMod;
    float StepHeightModTimer;
    const float fCastDepthC;
    unsigned int iNumCollisions;
    unsigned int uiStickyCollisionGroup;
    bool bAllSurfacesStopped;
    bool bStickyCollisions;
    bool bFakeSupport;
    bool bCalculatePitch;
    bool bUseBumper;
    bool bHasBumper;
    bool bInAirPreMove;

    // Q14: Reach the two virtual methods through inline accessors.
    __forceinline bhkWorld* GetWorld() const { return GetWorldImpl(); }
    __forceinline hknpBodyId GetBodyId() const { return GetBodyIdImpl(); }
    void Reset();
    void SetSupportBody(bhkNPCollisionObject* apSupportBody);
    hknpShape* GetShape() const;
    void HandleBumpedCharacter(bhkCharacterController& arCharCon, const hkContactPoint& arContact);
    bool IsRBController() const;
    static bool IsHurtfulBody(const hknpBody& arBody, const hknpMotion& arBodyMotion);
    void ProcessHurtfulBody(const hknpBodyId& arBodyId, const hkContactPoint& arContactPointC);
    // Q14: Read individual flags by bit number. Apply masks and clear the support fields through the base.
    __forceinline bool HasFlag(unsigned int bit) const { return ((iFlags >> bit) & 1) != 0; }
    __forceinline void SetFlags(unsigned int flags) { iFlags |= flags; }
    __forceinline void SetFlagState(unsigned int mask, bool on) { if (on) SetFlags(mask); else ClearFlags(mask); }
    __forceinline void ClearFlags(unsigned int flags) { iFlags &= ~flags; }
    __forceinline void ClearSupportMaterial() {
        eSupportMaterial = 0;
        eSupportLayer = 0;
    }
protected:
    static bhkCharacterController* GetCharController(const hknpBSWorld* apWorld, const hknpBodyId& arBodyId);
    bool IsStep(const hknpCharacterProxy::Contact& arResult);
    void SetSupportMaterial(const hknpCharacterProxy::Contact& arResultC);
};

class bhkCharRigidBodyController : public bhkCharacterController {
public:
    void AddDynamicBodyContact(const hknpCharacterRigidBody::ContactPointInfo& arContact);
};

class hknpCharacterProxyListener : public hkReferencedObject {};

struct hknpCollisionQueryType {
    enum Enum : int;
};
struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
    hkInplaceArray<hknpCollisionResult, 10, hkContainerHeapAllocator> m_hits;
};
class bhkCharacterPointCollector : public hknpAllHitsCollector {
public:
    struct CollisionData;
    hknpBodyId CharBodyId;
    const bhkCharacterPointCollector* pStartCollector;
    const bhkWorld* pWorld;
    BSTArray<CollisionData, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> CollisionA;
};
class bhkCharacterProxy : public NiObject {
public:
    hkRefPtr<hkReferencedObject> spProxyNP;
    bhkCharacterPointCollector m_ignoredCollisionStartCollector;
};

class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController {
public:
    virtual void processConstraintsCallback(const hknpCharacterProxy* apProxy,
                                            const hkArray<hknpCharacterProxy::Contact, hkContainerHeapAllocator>& arManifold,
                                            hkSimplexSolverInput& arInput);
    hkVector4f CachedPredictedPosition;
    bhkCharacterProxy Proxy;
    unsigned int NoSupportShapeKey;
    bool bNoStairFixup;
    bhkCharProxyManager::ThreadLocalCharRBDeferredCmds* pDeferredCommands;
};

// src: PC_PDB_2019 class layouts
static_assert(offsetof(hknpCompoundShape, m_instances) == 0x60, "hknpCompoundShape::m_instances");
static_assert(offsetof(hknpShapeInstance, m_shape) == 0x50, "hknpShapeInstance::m_shape");
static_assert(offsetof(hknpShapeInstance, m_padding) == 0x5c, "hknpShapeInstance::m_padding");
static_assert(sizeof(hknpBodyManager) == 0xc8, "hknpBodyManager size");
static_assert(sizeof(hknpMotionManager) == 0x48, "hknpMotionManager size");
static_assert(offsetof(hknpBodyManager, m_bodies) == 0x10, "hknpBodyManager::m_bodies");
static_assert(offsetof(hknpMotionManager, m_motions) == 0x8, "hknpMotionManager::m_motions");
static_assert(offsetof(hknpWorld, m_bodyManager) == 0x10, "hknpWorld::m_bodyManager");
static_assert(offsetof(hknpWorld, m_motionManager) == 0xd8, "hknpWorld::m_motionManager");
static_assert(offsetof(hknpWorld, m_solverInfo) == 0x330, "hknpWorld::m_solverInfo");
static_assert(offsetof(hknpWorld, m_gravity) == 0x5b0, "hknpWorld::m_gravity");
static_assert(offsetof(hknpWorld, m_threadSafetyCheck) == 0x690, "hknpWorld::m_threadSafetyCheck");
static_assert(offsetof(bhkWorld, spWorldNP) == 0x60, "bhkWorld::spWorldNP");
static_assert(offsetof(hknpCharacterProxy, m_transform) == 0x40, "hknpCharacterProxy::m_transform");
static_assert(sizeof(hknpCharacterContext) == 0x60, "hknpCharacterContext size");
static_assert(offsetof(hknpCharacterContext, m_previousState) == 0x24, "hknpCharacterContext::m_previousState");
static_assert(offsetof(bhkCharacterController, ForwardVec) == 0x140, "bhkCharacterController::ForwardVec");
static_assert(offsetof(bhkCharacterController, InitialVelocity) == 0x170, "bhkCharacterController::InitialVelocity");
static_assert(offsetof(bhkCharacterController, hkSupportNorm) == 0x1e0, "bhkCharacterController::hkSupportNorm");
static_assert(offsetof(bhkCharacterController, CollisionBound) == 0x1f0, "bhkCharacterController::CollisionBound");
static_assert(offsetof(bhkCharacterController, pOrientationCtrl) == 0x268, "bhkCharacterController::pOrientationCtrl");
static_assert(offsetof(bhkCharacterController, SurfaceInfo) == 0x270, "bhkCharacterController::SurfaceInfo");
static_assert(offsetof(bhkCharacterController, Context) == 0x2a0, "bhkCharacterController::Context");
static_assert(offsetof(bhkCharacterController, iFlags) == 0x300, "bhkCharacterController::iFlags");
static_assert(offsetof(bhkCharacterController, spShapes) == 0x360, "bhkCharacterController::spShapes");
static_assert(offsetof(bhkCharacterController, iPriority) == 0x384, "bhkCharacterController::iPriority");
static_assert(offsetof(bhkCharacterController, iSupportCount) == 0x388, "bhkCharacterController::iSupportCount");
static_assert(offsetof(bhkCharacterController, DamageImpacts) == 0x3e8, "bhkCharacterController::DamageImpacts");
static_assert(offsetof(bhkCharacterController, fMaxSlope) == 0x418, "bhkCharacterController::fMaxSlope");
static_assert(offsetof(bhkCharacterController, eSupportMaterial) == 0x41c, "bhkCharacterController::eSupportMaterial");
static_assert(offsetof(bhkCharacterController, eSupportLayer) == 0x420, "bhkCharacterController::eSupportLayer");
static_assert(offsetof(bhkCharacterController, bAllSurfacesStopped) == 0x43c, "bhkCharacterController::bAllSurfacesStopped");
static_assert(sizeof(BSTHashMap<unsigned int, float, BSTDefaultScatterTable>) == 0x30, "BSTHashMap size");
static_assert(offsetof(bhkCharacterController, BumpedBodyIdExpirationM) == 0x3b0, "bhkCharacterController::BumpedBodyIdExpirationM");
static_assert(sizeof(bhkCharacterController) == 0x450, "bhkCharacterController size");
static_assert(sizeof(bhkCharacterPointCollector) == 0x420, "bhkCharacterPointCollector size");
static_assert(sizeof(bhkCharacterProxy) == 0x440, "bhkCharacterProxy size");
static_assert(offsetof(bhkCharProxyController, CachedPredictedPosition) == 0x460, "bhkCharProxyController::CachedPredictedPosition");
static_assert(offsetof(bhkCharProxyController, Proxy) == 0x470, "bhkCharProxyController::Proxy");
static_assert(offsetof(bhkCharProxyController, NoSupportShapeKey) == 0x8b0, "bhkCharProxyController::NoSupportShapeKey");
static_assert(offsetof(bhkCharProxyController, bNoStairFixup) == 0x8b4, "bhkCharProxyController::bNoStairFixup");
static_assert(offsetof(bhkCharProxyController, pDeferredCommands) == 0x8b8, "bhkCharProxyController::pDeferredCommands");
static_assert(sizeof(bhkCharProxyController) == 0x8c0, "bhkCharProxyController size");

// Top of a stilt capsule in world space; returns the capsule, or null when the instance is not one.
static __forceinline const hknpConvexShape* GetStiltSphereTop(const hknpCompoundShape* apCompound, hknpShapeInstanceId aId,
                                                              const hkTransformf& arTransform, hkVector4f& arTopOut) {
    const hknpConvexShape* pCapsule = static_cast<const hknpConvexShape*>(apCompound->getInstance(aId).m_shape.val());
    if (pCapsule && pCapsule->getType() == hknpShapeType::CAPSULE) {
        hkVector4f top = pCapsule->getVertices()[0];
        top(2) = top.getComponent<2>().getReal() + pCapsule->m_convexRadius;
        arTopOut.setTransformedPos(arTransform, top);
        return pCapsule;
    }
    return 0;
}

// src: PC_PDB_2019 0x141dc2eb0
void bhkCharProxyController::processConstraintsCallback(const hknpCharacterProxy* apProxy,
                                                        const hkArray<hknpCharacterProxy::Contact, hkContainerHeapAllocator>& arManifold,
                                                        hkSimplexSolverInput& arInput) {
    MemoryContext context(0x35);

    Reset();
    hkSupportNorm.setZero();
    ClearFlags(4);
    if (HasFlag(16)) {
        SetSupportBody(0);
        ClearSupportMaterial();
    }
    iSupportCount = 0;
    hkSupportNorm = bhkCharacterController_UpVecSC;

    bool bHaveSupportNorm = false;
    bool bStilts = false;
    hkVector4f quadStiltSphereTop1;
    hkVector4f quadStiltSphereTop2;
    float fStiltRadiusSq = 0.0f;
    int iExtraConstraints = 0;
    int iStoppedCount = 0;
    // Q14: Name the world before reading its physics world to preserve the plane dot product operand order.
    const bhkWorld* pBhkWorld = GetWorld();
    const hknpBSWorld* pWorld = pBhkWorld->spWorldNP;

    if ((iFlags & 0x80020) == 0x80000) {
        hknpShape* pShape = GetShape();
        if (spShapes[0])
            pShape = spShapes[0];
        if (pShape && pShape->getType() == hknpShapeType::DYNAMIC_COMPOUND) {
            const hknpCompoundShape* pCompound = static_cast<const hknpCompoundShape*>(pShape);
            hkLocalArray<hknpShapeInstanceId> instancesOut(3);
            pCompound->getAllInstanceIds(instancesOut);
            if (instancesOut.getSize() == 3) {
                if (GetStiltSphereTop(pCompound, instancesOut[1], apProxy->m_transform, quadStiltSphereTop1)) {
                    // Both lookups use the same instance id.
                    const hknpConvexShape* pCapsule =
                        GetStiltSphereTop(pCompound, instancesOut[1], apProxy->m_transform, quadStiltSphereTop2);
                    if (pCapsule) {
                        fStiltRadiusSq = pCapsule->m_convexRadius * 0.333f;
                        bStilts = true;
                        fStiltRadiusSq *= fStiltRadiusSq;
                    }
                }
            }
        }
    }

    bool bHitAnimStatic = false;
    const int iNumConstraints =
        arInput.m_numConstraints < arManifold.getSize() ? arInput.m_numConstraints : arManifold.getSize();
    for (int i = 0; i < iNumConstraints; ++i) {
        // Q14: Initialize both decisions before binding the surface to keep its load with the contact lookup.
        const hknpCharacterProxy::Contact& contact = arManifold[i];
        bool bSupport = false;
        bool bUseInputVelocity = false;
        hkSurfaceConstraintInfo& surface = arInput.m_constraints[i];
        const hknpBody& body = pWorld->getBody(contact.m_bodyB);
        const hknpMotion& motion = pWorld->getMotion(body.m_motionId);

        // Q14: Extract the signed layer before copying the plane. Read the up component by index.
        const int iLayer = body.m_collisionFilterInfo & 0x7f;
        hkVector4f tempSupportNormal = surface.m_plane;
        float fUp = contact.m_normal.getComponent(2).getReal();
        bHitAnimStatic |= iLayer == 2;
        // Q14: Compute the side constraint decision before initializing the support flag.
        bool bAddSideConstraint = !HasFlag(11);
        bool bCanSupport = true;

        switch (iLayer) {
        case 2:
            if (body.m_flags.anyIsSet(5)) {
                if (fUp > 0.0f)
                    surface.m_extraDownStaticFriction = 0.577f;
            }
            break;
        case 4:
        case 5:
        case 6:
        case 29:
            if (!body.m_flags.anyIsSet(5)) {
                if (GetMass(motion).getReal() < bhkCharacterController_fMoveLimitMass) {
                    bUseInputVelocity = true;
                    if (!HasFlag(16)) {
                        tempSupportNormal = xmm_000000003f8000000000000000000000;
                        fUp = real_3f800000;
                    }
                    bAddSideConstraint = false;
                }
            }
            break;
        case 30:
            if (HasFlag(27)) {
                bUseInputVelocity = true;
            } else {
                bhkCharacterController* pOther = GetCharController(pWorld, body.m_id);
                if (pOther) {
                    if (pOther->HasFlag(27)) {
                        bUseInputVelocity = true;
                    } else {
                        surface.m_plane(2) = 0.0f;
                        fUp = 0.0f;
                        surface.m_plane.normalizeIfNotZero<3>();

                        hkContactPoint tempContact;
                        tempContact.m_position = contact.m_position;
                        tempContact.m_separatingNormal = contact.m_normal;
                        if (pDeferredCommands) {
                            bhkCharProxyManager::HandleBumpedCharacterCmd cmd;
                            cmd.ContactPoint = tempContact;
                            cmd.pMyController = this;
                            cmd.pOtherController = pOther;
                            BSTArray_Add_bhkCharProxyManager_HandleBumpedCharacterCmd(&pDeferredCommands->HandleBumpedCharacterCmdA, cmd);
                        } else {
                            HandleBumpedCharacter(*pOther, tempContact);
                            if (BSTSingletonExplicit_pInstanceS_bhkCharacterCollisionHandler)
                                BSTSingletonExplicit_pInstanceS_bhkCharacterCollisionHandler->OnCharacterBumped(this, pOther);
                        }

                        hkVector4f velocity = InitialVelocity;
                        velocity.zeroComponent<2>();
                        if (velocity.allEqualZero<3>(hkSimdFloat32(0.0001f))) {
                            if (pOther->iPriority < iPriority)
                                bUseInputVelocity = true;
                        }
                        if (iFlags & 0x10004000)
                            surface.m_velocity.setZero();

                        if (pOther->IsRBController()) {
                            hknpCharacterRigidBody::ContactPointInfo charRBContact;
                            charRBContact.m_contactPoint.setFlipped(tempContact.m_position, tempContact.m_separatingNormal,
                                                                    contact.m_distance);
                            charRBContact.m_otherBodyId = GetBodyId();
                            bhkCharRigidBodyController* pOtherRB = static_cast<bhkCharRigidBodyController*>(pOther);
                            if (pDeferredCommands) {
                                bhkCharProxyManager::AddDynamicBodyContactCmd contactCmd;
                                contactCmd.ContactPoint = charRBContact;
                                contactCmd.pOtherController = pOtherRB;
                                pDeferredCommands->AddDynamicBodyContactCmdA.Add(contactCmd);
                            } else {
                                pOtherRB->AddDynamicBodyContact(charRBContact);
                            }
                        }
                    }
                }
            }
            bCanSupport = false;
            break;
        // Q14: Test both horizontal dot products with a vector comparison and a mask reduction.
        case 33:
            if (!HasFlag(27) && tempSupportNormal.dot<3>(g_vectorfConstants_43_m128_f32_0).notEqualZero().anyIsSet()) {
                surface.m_plane = tempSupportNormal;
                surface.m_plane.zeroComponent<2>();
                surface.m_plane.normalize<3>();
            } else {
                bUseInputVelocity = true;
            }
            bCanSupport = false;
            break;
        case 10:
            if (!body.m_flags.anyIsSet(5)) {
                if (!HasFlag(16)) {
                    tempSupportNormal = xmm_000000003f8000000000000000000000;
                    fUp = real_3f800000;
                    surface.m_dynamicFriction = 0.0f;
                    surface.m_velocity.setZero();
                }
                bAddSideConstraint = false;
                break;
            }
            // falls through: a keyframed tree is handled like any other body
        default:
            if (bStilts && !HasFlag(5)) {
                // Q14: Set the flag in each arm so the second distance test stays on the first miss.
                if (contact.m_position.distanceToSquared(quadStiltSphereTop1).getReal() < fStiltRadiusSq)
                    SetFlags(0x20);
                else if (contact.m_position.distanceToSquared(quadStiltSphereTop2).getReal() < fStiltRadiusSq)
                    SetFlags(0x20);
            }
            break;
        }

        bool bNoSupportShape = false;
        if (contact.m_shapeKeyA == NoSupportShapeKey && NoSupportShapeKey != 0xffffffff)
            bNoSupportShape = true;

        if (bUseInputVelocity) {
            surface.m_velocity = arInput.m_velocity;
        } else if (bCanSupport && fUp >= real_bb449ba6) {
            if (bNoSupportShape) {
                if (surface.m_plane.dot<3>(g_vectorfConstants_43_m128_f32_0).notEqualZero().anyIsSet()) {
                    surface.m_plane(2) = 0.0f;
                    surface.m_plane.normalize<3>();
                } else {
                    surface.m_velocity = arInput.m_velocity;
                }
            } else {
                bSupport = true;
                if (fUp < fMaxSlope) {
                    if (iLayer != 31) {
                        if (!IsStep(contact)) {
                            bSupport = !((bAddSideConstraint || HasFlag(11)) && fUp < 0.2f);
                            if (iExtraConstraints < 4 && bAddSideConstraint) {
                                hkSurfaceConstraintInfo& extra = arInput.m_constraints[arInput.m_numConstraints];
                                // Q14: Count the copy after assignment. Replace just its vertical component with a broadcast zero.
                                extra = surface;
                                ++iExtraConstraints;
                                extra.m_plane.setComponent<2>(hkSimdFloat32(0.0f));
                                extra.m_velocity.setZero();
                                extra.m_plane.normalize<3>();
                                ++arInput.m_numConstraints;
                                if (bSupport)
                                    ++iStoppedCount;
                            }
                        } else if (!bNoStairFixup) {
                            if (body.m_flags.anyIsSet(5)) {
                                if (!(iFlags & 0x1800))
                                    surface.m_dynamicFriction = 0.0f;
                                SetFlags(4);
                                // Q14: Snapshot the previous state before both calls to getState.
                                const hknpCharacterState::hknpCharacterStateType previousState = Context.m_previousState;
                                if (Context.getState() == previousState)
                                    SetFlags(0x400);
                                tempSupportNormal(2) = real_3f800000;
                                tempSupportNormal.normalize<3>();
                                surface.m_plane = tempSupportNormal;
                                if (!HasFlag(16))
                                    pOrientationCtrl->OnSupportContact(contact);
                            }
                        }
                    }
                } else {
                    if (!HasFlag(16))
                        pOrientationCtrl->OnSupportContact(contact);
                    const hknpCharacterState::hknpCharacterStateType previousState = Context.m_previousState;
                    if (Context.getState() == previousState)
                        SetFlags(0x400);
                    // Q14: Scale the original friction coefficient to keep its rounding.
                    if (!HasFlag(3))
                        surface.m_extraDownStaticFriction = 0.577f * 10.0f;
                }
            }
        }

        if (bSupport) {
            if (!body.m_flags.anyIsSet(5))
                surface.m_velocity.setZero();
            SetFlags(0x200);
            ++iSupportCount;
            SetSupportMaterial(arManifold[i]);
            // Q14: Update the accumulated normal directly in each arm.
            if (bHaveSupportNorm)
                hkSupportNorm.add(tempSupportNormal);
            else {
                hkSupportNorm = tempSupportNormal;
                bHaveSupportNorm = true;
            }
            if (HasFlag(16))
                SetSupportBody(bhkNPCollisionObject::Getbhk(pWorld, body.m_id));
        } else if (!HasFlag(16) && body.m_flags.anyIsSet(3)) {
            BSTEventSource_bhkNonSupportContactEvent_Notify(static_cast<BSTEventSource<bhkNonSupportContactEvent>*>(this),
                          bhkNonSupportContactEvent(arManifold[i].m_position, body.m_id, pWorld));
        }

        if (body.m_flags.anyIsSet(3) && (!bSupport || body.m_flags.anyIsSet(5)) && !HasFlag(16) && HasFlag(21) &&
            IsHurtfulBody(body, motion)) {
            ProcessHurtfulBody(body.m_id, hkContactPoint(contact.m_position, contact.m_normal));
        }
    }

    // Q14: Use one flag setter for both loop exits, including an empty manifold.
    SetFlagState(0x20000000, bHitAnimStatic);
    bAllSurfacesStopped = iSupportCount == iStoppedCount;
    hkSupportNorm.normalizeIfNotZero<3>();
}
}   // namespace ns_bhkCharProxyController_processConstraintsCallback
#pragma pop_macro("BSTALIGNEDHEAPARRAYALLOCATOR_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
