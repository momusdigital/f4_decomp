#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include "BSTEventSource.h"
#include "BSReadWriteLock.h"
#include "BSFixedString.h"

#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include <intrin.h>
#include <float.h>

// Layouts follow PC_PDB_2019. Names for local helpers, enum values, parameters of
// reconstructed declarations and unresolved virtual slots are ours.
// In Move the original local names are rot, hkt, pos, hkrot, fwd, characterRotation,
// newVelocity, characterForward, characterPitchRotation, xAxis, bumpedBodyMapIter,
// bodyIdValue and expirationTime. Other local names are ours.
namespace DirectX
{
typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

// Q14: Keep aligned vector and matrix storage and read the vector members of the constants.
struct __declspec(align(16)) XMVECTORI32
{
    union
    {
        int i[4];
        __m128 v;
    };
};

struct __declspec(align(16)) XMVECTORF32
{
    union
    {
        float f[4];
        __m128 v;
    };
};

struct __declspec(align(16)) XMMATRIX
{
    XMVECTOR r[4];
};

extern const XMVECTORI32 g_XMMask3;
extern const XMVECTORF32 g_XMOne;
extern const XMVECTORF32 g_XMNegateX;
extern const XMVECTORF32 g_XMIdentityR2;
extern const XMVECTORF32 g_XMIdentityR3;

const float XM_PI = 3.141592654f;
const float XM_2PI = 6.283185307f;
const float XM_1DIV2PI = 0.159154943f;
const float XM_PIDIV2 = 1.570796327f;

inline bool XMVector3NearEqual(FXMVECTOR V1, FXMVECTOR V2, FXMVECTOR Epsilon)
{
    XMVECTOR vDelta = _mm_sub_ps(V1, V2);
    XMVECTOR vTemp = _mm_setzero_ps();
    vTemp = _mm_sub_ps(vTemp, vDelta);
    vTemp = _mm_max_ps(vTemp, vDelta);
    vTemp = _mm_cmple_ps(vTemp, Epsilon);
    return (_mm_movemask_ps(vTemp) & 7) == 7;
}

inline XMVECTOR XMVectorMultiply(FXMVECTOR a, FXMVECTOR b) { return _mm_mul_ps(a, b); }

// Q14: Group the Y and X products first, then add Z in both transforms.
inline XMVECTOR XMVector3TransformNormal(FXMVECTOR V, const XMMATRIX& M)
{
    return _mm_add_ps(
        _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(V, V, _MM_SHUFFLE(1, 1, 1, 1)), M.r[1]),
                   _mm_mul_ps(_mm_shuffle_ps(V, V, _MM_SHUFFLE(0, 0, 0, 0)), M.r[0])),
        _mm_mul_ps(_mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2)), M.r[2]));
}

}

// Q14: Keep the scalar sine and cosine body visible and give each output its own float.
// @f4-second-body 0x14018a1b0
void DirectX_XMScalarSinCos(float* pSin, float* pCos, float Value)
{
    using namespace DirectX;
    float quotient = XM_1DIV2PI * Value;
    if (Value >= 0.0f)
        quotient = (float)((int)(quotient + 0.5f));
    else
        quotient = (float)((int)(quotient - 0.5f));
    float y = Value - XM_2PI * quotient;

    float sign;
    if (y > XM_PIDIV2)
    {
        y = XM_PI - y;
        sign = -1.0f;
    }
    else if (y < -XM_PIDIV2)
    {
        y = -XM_PI - y;
        sign = -1.0f;
    }
    else
    {
        sign = +1.0f;
    }

    float y2 = y * y;
    *pSin = (((((-2.3889859e-08f * y2 + 2.7525562e-06f) * y2 - 0.00019840874f) * y2 + 0.0083333310f) * y2 - 0.16666667f) * y2 + 1.0f) * y;
    float p = ((((-2.6051615e-07f * y2 + 2.4760495e-05f) * y2 - 0.0013888378f) * y2 + 0.041666638f) * y2 - 0.5f) * y2 + 1.0f;
    *pCos = sign * p;
}

namespace DirectX
{
// Q14: Build the first row directly and shuffle it for the second row.
inline XMMATRIX XMMatrixRotationZ(float Angle)
{
    float SinAngle;
    float CosAngle;
    DirectX_XMScalarSinCos(&SinAngle, &CosAngle, Angle);
    XMMATRIX M;
    M.r[0] = _mm_unpacklo_ps(_mm_set_ss(CosAngle), _mm_set_ss(SinAngle));
    M.r[1] = _mm_mul_ps(_mm_shuffle_ps(M.r[0], M.r[0], _MM_SHUFFLE(3, 2, 0, 1)), g_XMNegateX.v);
    M.r[2] = g_XMIdentityR2.v;
    M.r[3] = g_XMIdentityR3.v;
    return M;
}
}

// Q14: Use aligned NiMatrix3 row stores and loads for the inverse heading.
inline void NiMatrix3::MakeZRotation(float angle)
{
    using namespace DirectX;
    float s, c;
    DirectX_XMScalarSinCos(&s, &c, -angle);
    const __m128 cs = _mm_unpacklo_ps(_mm_set_ss(c), _mm_set_ss(s));
    _mm_store_ps(m_pEntry[0].m_pt, cs);
    _mm_store_ps(m_pEntry[1].m_pt, _mm_mul_ps(_mm_shuffle_ps(cs, cs, _MM_SHUFFLE(3, 2, 0, 1)), g_XMNegateX.v));
    _mm_store_ps(m_pEntry[2].m_pt, g_XMIdentityR2.v);
}

inline __m128 operator*(const NiMatrix3& mat, const NiPoint3A& point)
{
    const __m128 X = _mm_load_ps(mat.m_pEntry[0].m_pt);
    const __m128 Y = _mm_load_ps(mat.m_pEntry[1].m_pt);
    const __m128 Z = _mm_load_ps(mat.m_pEntry[2].m_pt);
    const __m128 p = point;
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(p, p, 0x55), Y),
                                 _mm_mul_ps(_mm_shuffle_ps(p, p, 0x00), X)),
                      _mm_mul_ps(_mm_shuffle_ps(p, p, 0xaa), Z));
}

#include "hknpCollisionTypes.h"
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// Q14: Bind the stream end by reference and snapshot it inside the capacity check.
inline void RecordTimer(const char* name)
{
    hkMonitorStream* stream = hkMonitorStream__m_instance.getData();
    char*& end = stream->m_end.ref();
    if (end < stream->m_capacityMinus16.val())
    {
        char* current = end;
        hkMonitorStream::TimerCommand* command = reinterpret_cast<hkMonitorStream::TimerCommand*>(current);
        command->m_commandAndMonitor = name;
        command->setTime();
        end = current + sizeof(hkMonitorStream::TimerCommand);
    }
}

extern "C" const char str_Et[];

extern __declspec(thread) unsigned int etMemContextS;

// Q14: Scope the thread context over all returns from Move.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned int auiContext) : uiOldContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiOldContext; }

private:
    unsigned int uiOldContext;
};

struct _RTL_CRITICAL_SECTION {
    struct _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    hkUint64 SpinCount;
};
class hkCriticalSection {
public:
    _RTL_CRITICAL_SECTION m_section;
};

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

class hkSlot;
template <typename T, typename INT, int MASK>
class hkPtrAndInt {
public:
    hkUint64 m_ptrAndInt;
};
class hkSignal {
public:
    hkPtrAndInt<hkSlot, unsigned int, 3> m_slots;
};

template <class Storage>
struct hkBitFieldStorage {
    Storage m_words;
    int m_numBits;
};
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

    struct ReadAccess {
        hknpThreadSafetyCheck& check;
        explicit ReadAccess(hknpThreadSafetyCheck& c) : check(c) { check.acquireReadAccess(); }
        ~ReadAccess() { check.releaseReadAccess(); }
    };
    // Q14: Inline the scoped read check and index the body array with the handle value.
    __forceinline hkBool32 isBodyAdded(hknpBodyId id) const
    {
        ReadAccess access(m_threadSafetyCheck);
        return isBodyValid(id) && m_bodyManager.m_bodies[id.m_value].m_flags.anyIsSet(3);
    }

    enum RebuildCachesMode
    {
        REBUILD_DELAYED = 0,
        REBUILD_NOW = 1
    };

    void enableBodyFlags(hknpBodyId bodyId, hknpCollisionFlags flags, RebuildCachesMode mode);
    void disableBodyFlags(hknpBodyId bodyId, hknpCollisionFlags flags, RebuildCachesMode mode);

    bool isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.m_value != 0x7fffffffu && bodyId.m_value < (hkUint32)m_bodyManager.m_bodies.getCapacity();
    }

};

class hknpBSWorld : public hknpWorld
{
public:
    void markForWrite();
    void unmarkForRead();
    void unmarkForWrite();
};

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

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// Q14: Keep the write guard and its mode local to the nonempty map path.
class bhkWorldWriteScope
{
public:
    explicit bhkWorldWriteScope(hknpBSWorld* apWorld) : iMode(1)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            pWorld = apWorld;
            if (pWorld)
                pWorld->markForWrite();
        }
        else
        {
            pWorld = 0;
            iMode = 2;
        }
    }
    ~bhkWorldWriteScope()
    {
        if (pWorld)
        {
            if (iMode == 0)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    int iMode;
    hknpBSWorld* pWorld;
};

class bhkCharacterController;

class hknpCharacterState : public hkReferencedObject
{
public:
    enum hknpCharacterStateType
    {
        HK_CHARACTER_ON_GROUND = 0,
        HK_CHARACTER_JUMPING = 1,
        HK_CHARACTER_IN_AIR = 2,
        HK_CHARACTER_CLIMBING = 3,
        HK_CHARACTER_FLYING = 4,
        HK_CHARACTER_USER_STATE_0 = 5,
        HK_CHARACTER_USER_STATE_1 = 6
    };

    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
};

class bhkCharacterState : public hknpCharacterState
{
public:
    virtual void Update(bhkCharacterController& arInput);
};

class hknpCharacterStateManager
{
public:
    hknpCharacterState* getState(hknpCharacterState::hknpCharacterStateType state) const;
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

class bhkICharOrientationController
{
public:
    virtual ~bhkICharOrientationController();
    virtual void SetSizeImpl(); virtual void UpdateSupportQueryLocationsImpl(); virtual void AddToClosestSupportImpl(); virtual void AdjustCastBasedOnSupportImpl(); virtual void AdjustMovingBumpedObjectImpl();
    virtual void ApplyRotationForBumpedCharacterImpl(); virtual void IsContactPointTooHighImpl(); virtual void CalculatePitchAndRollImpl(); virtual void ResetSupportImpl(); virtual void IsReleasableImpl();
    virtual void UpdateSupportedImpl(); virtual void SetWorldImpl();
    virtual void UpdateNoSimImpl();
};

class hkStepInfo {
public:
    hkPadSpu<float> m_startTime;
    hkPadSpu<float> m_endTime;
    hkPadSpu<float> m_deltaTime;
    hkPadSpu<float> m_invDeltaTime;
};

class NiExtraData : public NiObject {
public:
    BSFixedString kName;
};
class BSBound : public NiExtraData {
public:
    NiPoint3 Center;
    NiPoint3 Extents;
};

namespace BSCRC32
{
void GenerateCRC(unsigned int& aruiResult, unsigned int auiKey, unsigned int auiSeed);
}

struct BSTScatterTableDefaultKVStorage
{
};
template <class KEY> struct BSTScatterTableDefaultHashPolicy
{
};
template <class KEY, class VALUE, class STORAGE> struct BSTScatterTableEntry
{
    KEY key;
    VALUE value;
    BSTScatterTableEntry* pNext;
};
template <class ENTRY> struct BSTScatterTableHeapAllocator
{
};
template <class KEY, class VALUE, class STORAGE, class HASH, class ALLOCATOR, int N> struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<KEY, VALUE, STORAGE> Entry;
    typedef KEY KeyType;
    typedef VALUE ValueType;
    typedef HASH HashPolicy;
    typedef ALLOCATOR Allocator;
};

template <class TRAITS> class BSTScatterTableKernel : public TRAITS, public TRAITS::HashPolicy
{
public:
    hkUint32 uiSize;
    hkUint32 uiFree;
    hkUint32 uiLastFree;
    typename TRAITS::Entry* pTerminator;
};

template <class TRAITS> class BSTScatterTableBase : public BSTScatterTableKernel<TRAITS>, public TRAITS::Allocator
{
public:
    typedef typename TRAITS::Entry Entry;

    // Q14: Copy iterator fields separately, scan to the next occupied slot and use a conditional end pointer.
    struct Iterator
    {
        Entry* pEntry;
        Entry* pEnd;

        void SkipEmpty()
        {
            bool bFound = false;
            while (!bFound && pEntry < pEnd)
            {
                if (pEntry->pNext)
                    bFound = true;
                else
                    ++pEntry;
            }
        }
        void Advance()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
        }
        Iterator() {}
        Iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        Iterator& operator=(const Iterator& arRhs) { pEntry = arRhs.pEntry; pEnd = arRhs.pEnd; return *this; }
        void Get(typename TRAITS::KeyType& arKey, typename TRAITS::ValueType& arValue) const { if (pEntry) { arKey = pEntry->key; arValue = pEntry->value; } }
        void SetValue(typename TRAITS::ValueType afValue) { if (pEntry) pEntry->value = afValue; }
        bool operator!=(const Iterator& arRhs) const { return pEntry != arRhs.pEntry; }
    };

    Iterator begin()
    {
        Entry* pCur = 0;
        Entry* pStop = 0;
        if (pTable)
        {
            pCur = pTable;
            pStop = pTable + uiSize;
            bool bFound = false;
            while (!bFound && pCur < pStop)
            {
                if (pCur->pNext)
                    bFound = true;
                else
                    ++pCur;
            }
        }
        return Iterator(pCur, pStop);
    }
    Iterator end() const { Entry* pStop = pTable ? pTable + uiSize : 0; return Iterator(pStop, pStop); }
    bool empty() const { return (uiSize - uiFree) == 0; }
    Entry* pTable;
};

template <class K, class V> struct BSTDefaultScatterTable
{
    typedef BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> Traits;
    typedef BSTScatterTableBase<Traits> Table;
};

typedef BSTDefaultScatterTable<unsigned int, float>::Table BodyTable;

// Q14: Expose removal with a const reference input, explicit return slot and whole iterator result.
// @f4-second-body 0x1405d2110
BodyTable::Iterator* BSTScatterTableBase_RemoveAtImpl_float_Iterator(BodyTable* table, BodyTable::Iterator* result, const BodyTable::Iterator& arIter)
{
    typedef BodyTable::Entry Entry;
    typedef BodyTable::Iterator Iterator;
    Entry* pCurrent = arIter.pEntry;
    if (pCurrent)
    {
        Entry* pRemoved = pCurrent->pNext;
        if (pRemoved)
        {
            if (pRemoved == table->pTerminator)
            {
                hkUint32 uiHash;
                BSCRC32::GenerateCRC(uiHash, pCurrent->key, 0);
                Entry* pFirst = table->pTable + ((table->uiSize - 1) & uiHash);
                if (pFirst != pCurrent)
                {
                    Entry* pPrevious = pFirst;
                    while (pPrevious->pNext != pCurrent)
                        pPrevious = pPrevious->pNext;
                    pPrevious->pNext = table->pTerminator;
                }
                pRemoved = pCurrent;
                ++pCurrent;
            }
            else
            {
                pCurrent->key = pRemoved->key;
                pCurrent->value = pRemoved->value;
                pCurrent->pNext = pRemoved->pNext;
                if (pRemoved < pCurrent)
                    ++pCurrent;
            }
            pRemoved->pNext = 0;
            ++table->uiFree;
        }
        Iterator kNext(pCurrent, arIter.pEnd);
        kNext.SkipEmpty();
        pCurrent = kNext.pEntry;
    }
    *result = Iterator(pCurrent, arIter.pEnd);
    return result;
}

template <class K, class V, template <class, class> class TableType>
struct BSTHashMapTraits {};

template <class K, class V, template <class, class> class TableType>
class BSTHashMap
{
public:
    typedef typename TableType<K, V>::Table Table;
    typedef typename Table::Iterator Iterator;
    Iterator RemoveAt(const Iterator& it)
    {
        Iterator next;
        BSTScatterTableBase_RemoveAtImpl_float_Iterator(&table, &next, it);
        return next;
    }
    // Q14: Model the traits and table as members to avoid a base conversion on the table address.
    BSTHashMapTraits<K, V, TableType> traits;
    Table table;
};

// Q14: Align the movement points for vector access.
struct __declspec(align(16)) MoveData
{
    NiPoint3A Angle;
    NiPoint3A Displacement;
    float fTime;
    float fCurrMoveSpeed;
    bool bVisible;
    bool bDeferMove;
    bool ForceAllowZTranslation;
};

enum MOVE_RESULTS
{
    MOVE_RESULT_MOVED = 0,
    MOVE_RESULT_NOT_MOVED = 1,
    MOVE_RESULT_DEFERRED = 2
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

    class NiAVObject* m_pkSceneObject;
    unsigned short m_uFlags;
    NiPointer<class bhkPhysicsSystem> spSystem;
    unsigned int uiSystemBodyIdx;
};

class bhkNPCollisionObjectUnlinked : public bhkNPCollisionObject {};
class bhkNonSupportContactEvent;
template <class T> class BSScrapArray;

class bhkCharacterController : public bhkNPCollisionObjectUnlinked,
                               public BSTEventSource<class bhkCharacterMoveFinishEvent>,
                               public BSTEventSource<bhkNonSupportContactEvent>,
                               public BSTEventSource<class bhkCharacterStateChangeEvent> {
public:
    enum SHAPE_TYPES : int;
    enum CHARACTER_SIZE : int;

    MOVE_RESULTS Move(MoveData& arData);

    void ClearPreviousStepCachedData();
    void ClearHurtfulHits();
    bool IsRBController() const;
    float ApplyRotationModifier(float afAngle, float afTime);
    void ApplyRotation(const hkQuaternionf& arRotation, bool abForce);
    bool CalculatePitchAndRoll();
    void GetPosition(NiPoint3& arPos) const;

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
    virtual const hknpBody* GetBodyImpl() const = 0;
    virtual bool SetShapeImpl(hknpShape*, const hkVector4f&) = 0;
    virtual float GetVDBAlpha() const = 0;
    virtual bool GetCurrentCollisionsImpl(BSScrapArray<const hknpBody*>&) = 0;
    virtual bool HasPhysicsStepSubscriptionsImpl() const = 0;
    virtual bool AddPhysicsStepSubscriptionsImpl() = 0;
    virtual bool RemovePhysicsStepSubscriptionsImpl() = 0;
    virtual void RotateImpl(const hkTransformf&, bool) = 0;
    virtual void SendEventOnNonSupportContactsImpl(BSTEventSink<bhkNonSupportContactEvent>&, bool) = 0;
    virtual void ApplyMoveImmediately() = 0;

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
};

static_assert(sizeof(MoveData) == 48, "MoveData");
static_assert(sizeof(BodyTable) == 40, "BodyTable");
static_assert(sizeof(BSTHashMap<unsigned int, float, BSTDefaultScatterTable>) == 48, "BSTHashMap");
static_assert(sizeof(hknpCharacterContext) == 96, "hknpCharacterContext");
static_assert(sizeof(bhkCharacterController) == 1104, "bhkCharacterController");

extern "C" const float fHk2BSScaleSC_bhkCharacterController;
// Q14: Keep the file-local reciprocal and XYZ scale initializers together.
static const float fBS2HkScaleSC_bhkCharacterController = 1.0f / fHk2BSScaleSC_bhkCharacterController;
static __m128 vBS2HkScaleSC_bhkCharacterController = { fBS2HkScaleSC_bhkCharacterController, fBS2HkScaleSC_bhkCharacterController, fBS2HkScaleSC_bhkCharacterController, 0.0f };
extern hkVector4f bhkCharacterController_UpVecSC;
extern float bhkWorld_fStepTimeS;
extern unsigned int bhkWorld_uiNumPhysicsStepsS;
extern float bhkWorld_fDeltaTimeS;

// Q14: Assign the aligned zero and displacement points after construction.
struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
    using NiPoint3A::operator=;
};

extern const float bhkCharacterController_fGravFrictionDampSpeed;

extern const float real_40400000;
extern const float bhkCharacterController_fCalculatePitchTimeOut;

// Q14: Extract the flag by shifting.
inline bool IsFlagBitSet(unsigned int auiFlags, unsigned int auiBit)
{
    return ((auiFlags >> auiBit) & 1) != 0;
}

extern const hkSimdFloat32 xmm_3a83126f3a83126f3a83126f3a83126f;

// Q14: Clear sign bits with paired shifts and compare three lanes.
inline bool EqualXYZ(const hkVector4f& a, const hkVector4f& b)
{
    const __m128i diff = _mm_castps_si128(_mm_sub_ps(a.m_quad, b.m_quad));
    const __m128 magnitude = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(diff, 1), 1));
    return (_mm_movemask_ps(_mm_cmple_ps(magnitude, xmm_3a83126f3a83126f3a83126f3a83126f.m_real)) & 7) == 7;
}

// Q14: Scale the three component arguments by one reciprocal.
inline NiPoint3 Velocity(float dx, float dy, float dz, float dt)
{
    const float rate = 1.0f / dt;
    return NiPoint3(dx * rate, dy * rate, dz * rate);
}

// Q14: Copy scalar lanes explicitly in both directions.
inline NiPoint3 ToNiPoint3(DirectX::FXMVECTOR kV)
{
    NiPoint3 kResult;
    kResult.x = kV.m128_f32[0];
    kResult.y = kV.m128_f32[1];
    kResult.z = kV.m128_f32[2];
    return kResult;
}

inline void ConvertPosition(const NiPoint3& arSource, hkVector4f& arDest)
{
    const float fScale = fBS2HkScaleSC_bhkCharacterController;
    arDest.m_quad.m128_f32[0] = fScale * arSource.x;
    arDest.m_quad.m128_f32[1] = fScale * arSource.y;
    arDest.m_quad.m128_f32[2] = fScale * arSource.z;
    arDest.m_quad.m128_f32[3] = 0.0f;
}

inline hkVector4f ConvertPosition(const NiPoint3& source)
{
    hkVector4f v;
    ConvertPosition(source, v);
    return v;
}

// src: PC_PDB_2019 0x141d99830
MOVE_RESULTS bhkCharacterController::Move(MoveData& arData)
{
    MemoryContextScope kMemoryContext(0x38);
    if (Context.getState() == hknpCharacterState::HK_CHARACTER_FLYING)
    {
        RecordTimer("Ttupdate character state");
        iFlags &= ~0x20000u;
        fPitchAngle = arData.Angle.x;
        fRollAngle = arData.Angle.y;
        NiMatrix3 rot;
        hkTransformf hkt;
        GetTransformImpl(hkt);
        // Q14: Stage masked rows through a rotation reference and two matrices.
        hkRotationf& rotationBasis = hkt.getRotation();
        DirectX::XMMATRIX kRot;
        kRot.r[0] = _mm_and_ps(rotationBasis.getColumn<0>().m_quad, DirectX::g_XMMask3.v);
        kRot.r[1] = _mm_and_ps(rotationBasis.getColumn<1>().m_quad, DirectX::g_XMMask3.v);
        kRot.r[2] = _mm_and_ps(rotationBasis.getColumn<2>().m_quad, DirectX::g_XMMask3.v);
        // Q14: Store and reload the aligned displacement, alias the angles and scale through XMVectorMultiply.
        _mm_store_ps(&arData.Displacement.x, DirectX::XMVector3TransformNormal(arData.Displacement, kRot));
        const NiPoint3& angle = arData.Angle;
        const __m128 pos = _mm_add_ps(
            _mm_and_ps(DirectX::XMVectorMultiply(_mm_load_ps(&arData.Displacement.x), vBS2HkScaleSC_bhkCharacterController), DirectX::g_XMMask3.v),
            hkt.getTranslation().m_quad);
        rot.FromEulerAnglesZXY(angle.z, angle.x, angle.y);
        DirectX::XMMATRIX kNewRot;
        kNewRot.r[0] = _mm_and_ps(_mm_load_ps(rot.m_pEntry[0].m_pt), DirectX::g_XMMask3.v);
        kNewRot.r[1] = _mm_and_ps(_mm_load_ps(rot.m_pEntry[1].m_pt), DirectX::g_XMMask3.v);
        kNewRot.r[2] = _mm_and_ps(_mm_load_ps(rot.m_pEntry[2].m_pt), DirectX::g_XMMask3.v);
        kNewRot.r[3] = pos;
        rotationBasis.getColumn<0>().m_quad = kNewRot.r[0];
        rotationBasis.getColumn<1>().m_quad = kNewRot.r[1];
        rotationBasis.getColumn<2>().m_quad = kNewRot.r[2];
        hkt.getTranslation().m_quad = kNewRot.r[3];
        SetTransformImpl(hkt);
        ClearPreviousStepCachedData();
        const hknpCharacterStateManager* pStateManager = Context.m_stateManager;
        static_cast<bhkCharacterState*>(pStateManager->getState(Context.getState()))->Update(*this);
        // Q14: Select a point before converting the cached velocity to world units.
        CachedLinearVelocity = arData.fTime > 0.0f
            ? ToNiPoint3(_mm_mul_ps(_mm_div_ps(DirectX::g_XMOne.v, _mm_set1_ps(arData.fTime)),
                                    arData.Displacement))
            : NiPoint3::ZERO;
        ConvertPosition(CachedLinearVelocity, OutVelocity);
        arData.bDeferMove = false;
        FinishMoveImpl(arData);
        RecordTimer(str_Et);
        return MOVE_RESULT_MOVED;
    }

    iFlags &= ~0x90u;
    ClearHurtfulHits();
    spBumpedBody = 0;
    fBumpedForce = 0.0f;
    spBumpedCharCollisionObject = 0;
    bInAirPreMove = Context.getState() == hknpCharacterState::HK_CHARACTER_IN_AIR ||
                    Context.getState() == hknpCharacterState::HK_CHARACTER_JUMPING ||
                    eWantState == hknpCharacterState::HK_CHARACTER_JUMPING;
    fSpeedPct = arData.fCurrMoveSpeed / bhkCharacterController_fGravFrictionDampSpeed;
    const float fTime = arData.fTime;
    bhkWorld* pWorld = GetWorldImpl();
    if (arData.fTime <= 0.0001f || !pWorld)
        return MOVE_RESULT_NOT_MOVED;

    AlignedPoint3A zero;
    zero = NiPoint3::ZERO;
    const bool bNoDisplacement =
        DirectX::XMVector3NearEqual(arData.Displacement, zero, _mm_set1_ps(0.05f));
    if (!bNoDisplacement)
    {
        if (iPushCount != 0)
        {
            PushDelta.m_quad = _mm_setzero_ps();
            iPushCount = 0;
        }
        fRotMod = 0.0f;
        fRotModTime = 0.0f;
    }
    bool bStopped;
    if (bNoDisplacement && EqualXYZ(VelocityMod, hkVector4f::getConstant<HK_QUADREAL_0>()))
    {
        iFlags &= ~8u;
        bStopped = true;
    }
    else
    {
        iFlags |= 8;
        bStopped = false;
    }

    RecordTimer("TtCharacter movement");
    MOVE_RESULTS eResult;
    const bool bWarp = (iFlags >> 17) & 1;
    if (!bWarp)
    {
        const bool bRBController = IsRBController();
        arData.Angle.z = ApplyRotationModifier(arData.Angle.z, arData.fTime);
        hkQuaternionf hkrot;
        hkrot.setAxisAngle(bhkCharacterController_UpVecSC, -arData.Angle.z);
        float fStepTime;
        if (bRBController)
            fStepTime = bhkWorld_fStepTimeS;
        else if (arData.bDeferMove)
            fStepTime = bhkWorld_uiNumPhysicsStepsS * bhkWorld_fStepTimeS;
        else
            fStepTime = arData.fTime;
        StepInfo.m_deltaTime = fStepTime;
        StepInfo.m_invDeltaTime = fStepTime > 0.0f ? 1.0f / fStepTime : 0.0f;
        // Q14: Use the vector matrix for forward heading and NiMatrix3 for inverse heading.
        DirectX::XMMATRIX characterRotation = DirectX::XMMatrixRotationZ(-arData.Angle.z);
        AlignedPoint3A displacement;
        displacement = DirectX::XMVector3TransformNormal(arData.Displacement, characterRotation);
        AlignedPoint3A newVelocity;
        float fVelocityDivisor;
        if ((bRBController || arData.bDeferMove) && bhkWorld_fDeltaTimeS > 0.0f)
            fVelocityDivisor = bhkWorld_fDeltaTimeS;
        else
            fVelocityDivisor = arData.fTime;
        newVelocity = Velocity(displacement.x, displacement.y, displacement.z, fVelocityDivisor);
        NiMatrix3 characterRotationInverse;
        characterRotationInverse.MakeZRotation(-arData.Angle.z);
        newVelocity = characterRotationInverse * newVelocity;
        if (Context.getState() != hknpCharacterState::HK_CHARACTER_USER_STATE_0 && !IsFlagBitSet(iFlags, 11) &&
            Context.getState() != hknpCharacterState::HK_CHARACTER_USER_STATE_1 && !arData.ForceAllowZTranslation)
        {
            newVelocity.z = 0.0f;
        }
        Direction.m_quad = _mm_and_ps(_mm_mul_ps(newVelocity, vBS2HkScaleSC_bhkCharacterController), DirectX::g_XMMask3.v);
        const hknpCharacterState::hknpCharacterStateType eState = Context.getState();
        if (eState >= hknpCharacterState::HK_CHARACTER_FLYING && eState <= hknpCharacterState::HK_CHARACTER_USER_STATE_1 &&
            arData.Angle.x != 0.0f)
        {
            hkVector4f xAxis;
            xAxis.m_quad = _mm_set_ps(0.0f, 0.0f, 0.0f, -1.0f);
            hkQuaternionf characterPitchRotation;
            characterPitchRotation.setAxisAngle(xAxis, arData.Angle.x);
            Direction.setRotatedDir(characterPitchRotation, Direction);
        }
        RotCenter.m_quad.m128_f32[2] = fCenter;
        ApplyRotation(hkrot, false);
        hkVector4f fwd;
        fwd.m_quad = _mm_set_ps(0.0f, 0.0f, -1.0f, 0.0f);
        hkVector4f characterForward;
        characterForward.setRotatedDir(hkrot, fwd);
        if (!bStopped || !EqualXYZ(characterForward, ForwardVec) ||
            Context.getState() == hknpCharacterState::HK_CHARACTER_USER_STATE_0)
        {
            fCalculatePitchTimer = bhkCharacterController_fCalculatePitchTimeOut;
        }
        ForwardVec = characterForward;
        if (!arData.bDeferMove && !bRBController)
        {
            ApplyMoveImmediately();
            CalculatePitchAndRoll();
            eResult = MOVE_RESULT_MOVED;
        }
        else
        {
            eResult = MOVE_RESULT_DEFERRED;
        }
    }
    else
    {
        DirectX::XMMATRIX characterRotation = DirectX::XMMatrixRotationZ(-arData.Angle.z);
        arData.Displacement = DirectX::XMVector3TransformNormal(arData.Displacement, characterRotation);
        NiPoint3 pos;
        GetPosition(pos);
        const NiPoint3 kNewPos = pos + arData.Displacement;
        arData.Angle.z = ApplyRotationModifier(arData.Angle.z, arData.fTime);
        hkQuaternionf hkrot;
        hkrot.setAxisAngle(bhkCharacterController_UpVecSC, -arData.Angle.z);
        ApplyRotation(hkrot, true);
        // Q14: Pass the converted warp position as a temporary.
        SetPositionImpl(ConvertPosition(kNewPos), true, true);
        pOrientationCtrl->UpdateNoSimImpl();
        arData.bDeferMove = false;
        eResult = MOVE_RESULT_MOVED;
    }

    if (!BumpedBodyIdExpirationM.table.empty())
    {
        bhkWorldWriteScope kWriteScope(pWorld->spWorldNP);
        hknpBSWorld* pWorldNP = pWorld->spWorldNP;
        BodyTable::Iterator bumpedBodyMapIter = BumpedBodyIdExpirationM.table.begin();
        while (bumpedBodyMapIter != BumpedBodyIdExpirationM.table.end())
        {
            unsigned int bodyIdValue;
            float expirationTime;
            bumpedBodyMapIter.Get(bodyIdValue, expirationTime);
            // Q14: Read the unsigned key first and construct one handle for both flag paths.
            const hknpBodyId bodyId(bodyIdValue);
            if (expirationTime == FLT_MAX)
            {
                // Q14: Read the three-second duration from its constant slot.
                expirationTime = real_40400000;
            }
            else
            {
                expirationTime -= fTime;
                if (expirationTime <= 0.0f)
                {
                    bumpedBodyMapIter = BumpedBodyIdExpirationM.RemoveAt(bumpedBodyMapIter);
                    if (pWorldNP->isBodyAdded(bodyId))
                    {
                        pWorldNP->disableBodyFlags(bodyId, hknpCollisionFlags(0x8000000), hknpWorld::REBUILD_NOW);
                    }
                    continue;
                }
            }
            bumpedBodyMapIter.SetValue(expirationTime);
            if (pWorldNP->isBodyAdded(bodyId))
            {
                pWorldNP->enableBodyFlags(bodyId, hknpCollisionFlags(0x8000000), hknpWorld::REBUILD_NOW);
            }
            bumpedBodyMapIter.Advance();
        }
    }

    if (StepHeightModTimer > 0.0f)
    {
        StepHeightModTimer -= fTime;
        if (!(StepHeightModTimer > 0.0f))
            StepHeightMod = 0.0f;
    }
    if (fCalculatePitchTimer > 0.0f)
        fCalculatePitchTimer -= fTime;
    iFlags &= ~0x1000u;
    FinishMoveImpl(arData);
    RecordTimer(str_Et);
    return eResult;
}
