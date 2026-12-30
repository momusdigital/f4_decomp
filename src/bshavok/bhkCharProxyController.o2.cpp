// Functions of bshavok/bhkCharProxyController in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkCharProxyController
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiExtraData.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "BSTEventSource.h"
#include "havok_base.h"
#include "NiPointer.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiAVObject.h"
#include "hknpCollisionTypes.h"
#include "types/bhkPhysicsSystem.h"
#include "types/bhkCharacterMoveFinishEvent.h"
#include "types/bhkCharacterStateChangeEvent.h"
#include "types/hkStepInfo.h"
#include "types/BSBound.h"
#include "types/hknpCharacterProxyListener.h"

// @f4 0x141dc4350  bshavok/bhkCharProxyController.cpp:1188
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_bhkCharProxyController_BeforeWholePhysicsUpdate {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkCharProxyController
#define HKMASKALIGN_SPECIAL_MEMBERS

// Stand-ins built from the PDB layouts; the thread-local profile scope and the
// flat controller stand-ins are the smallest forms this function needs.

extern unsigned long hkMonitorStream_m_instance;
extern float real_3f800000;
extern float real_3d4ccccd;
extern hkVector4f g_vectorfConstants_33_m128_f32_0;
extern char str_Et;




class bhkNPCollisionObject;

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
    };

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

static __forceinline void ProfileMarkerBegin(const char* name)
{
    hkMonitorStream* stream = (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
    if (stream->memoryAvailable())
    {
        hkMonitorStream::TimerCommand* entry = (hkMonitorStream::TimerCommand*)stream->getEnd();
        entry->m_commandAndMonitor = name;
        entry->m_time0 = (unsigned int)__rdtsc();
        stream->setEnd((char*)(entry + 1));
    }
}

static __forceinline void ProfileMarkerEnd()
{
    hkMonitorStream* stream = (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
    if (stream->memoryAvailable())
    {
        hkMonitorStream::TimerCommand* entry = (hkMonitorStream::TimerCommand*)stream->getEnd();
        entry->m_commandAndMonitor = &str_Et;
        unsigned int time = (unsigned int)__rdtsc();
        stream->setEnd((char*)(entry + 1));
        entry->m_time0 = time;
    }
}

class bhkCharacterController;

class hknpCharacterStateManager;

class hknpCharacterState
{
public:
    enum hknpCharacterStateType
    {
    };

    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThisReferencedObject() = 0;
    virtual void getType() = 0;
    virtual void update() = 0;
    virtual void change() = 0;
    virtual void enterState() = 0;
    virtual void leaveState() = 0;
};

class bhkCharacterState : public hknpCharacterState
{
public:
    virtual void Update(bhkCharacterController& controller) = 0;
};

class hknpCharacterStateManager
{
public:
    hknpCharacterState* getState(hknpCharacterState::hknpCharacterStateType stateType) const;
};

class hknpCharacterContext : public hkReferencedObject
{
public:
    enum CharacterType
    {
        HK_CHARACTER_PROXY = 0,
        HK_CHARACTER_RIGIDBODY = 1
    };

    hknpCharacterState::hknpCharacterStateType getState() const;

    CharacterType m_characterType;                                  // 0x10
    const hknpCharacterStateManager* m_stateManager;                // 0x18
    hknpCharacterState::hknpCharacterStateType m_currentState;      // 0x20
    hknpCharacterState::hknpCharacterStateType m_previousState;     // 0x24
    hkBool m_filterEnable;                                          // 0x28
    hkReal m_maxLinearAcceleration;                                 // 0x2c
    hkReal m_maxLinearSpeed;                                        // 0x30
    hkReal m_gain;                                                  // 0x34
    hkVector4f m_previousSurfaceVelocity;                           // 0x40
    int m_numUpdatesInCurrentState;                                 // 0x50
};

class hknpCharacterSurfaceInfo
{
public:
    enum SupportedState
    {
        UNSUPPORTED = 0,
        SLIDING = 1,
        SUPPORTED = 2
    };

    hkBool m_isSurfaceDynamic;                          // 0x0
    hkEnum<SupportedState, hkUint8> m_supportedState;   // 0x1
    hkReal m_surfaceDistanceExcess;                     // 0x4
    hkVector4f m_surfaceNormal;                         // 0x10
    hkVector4f m_surfaceVelocity;                       // 0x20
};

class bhkICharOrientationController
{
public:
    virtual void unknown000() = 0;
    virtual void SetSizeImpl() = 0;
    virtual void UpdateSupportQueryLocationsImpl(bhkCharacterController& controller) = 0;
    virtual void AddToClosestSupportImpl() = 0;
    virtual void AdjustCastBasedOnSupportImpl() = 0;
    virtual void AdjustMovingBumpedObjectImpl() = 0;
    virtual void ApplyRotationForBumpedCharacterImpl() = 0;
    virtual void IsContactPointTooHighImpl() = 0;
    virtual void CalculatePitchAndRollImpl() = 0;
    virtual void ResetSupportImpl() = 0;
    virtual void IsReleasableImpl() = 0;
    virtual void UpdateSupportedImpl(bool& supported) = 0;
};


class bhkNPCollisionObject
{
public:
    virtual void unknown000() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetRTTI() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void IsSwitchNode() = 0;
    virtual void IsFadeNode() = 0;
    virtual void IsMultiBoundNode() = 0;
    virtual void IsGeometry() = 0;
    virtual void IsTriStrips() = 0;
    virtual void IsTriShape() = 0;
    virtual void IsDynamicTriShape() = 0;
    virtual void IsSegmentedTriShape() = 0;
    virtual void IsSubIndexTriShape() = 0;
    virtual void IsNiGeometry() = 0;
    virtual void IsNiTriBasedGeom() = 0;
    virtual void IsNiTriShape() = 0;
    virtual void IsParticlesGeom() = 0;
    virtual void IsParticleSystem() = 0;
    virtual void IsLinesGeom() = 0;
    virtual void IsLight() = 0;
    virtual void IsBhkNiCollisionObject() = 0;
    virtual void IsBhkBlendCollisionObject() = 0;
    virtual void IsBhkRigidBody() = 0;
    virtual void IsBhkLimitedHingeConstraint() = 0;
    virtual void IsbhkNPCollisionObject() = 0;
    virtual void CreateClone() = 0;
    virtual void LoadBinary() = 0;
    virtual void LinkObject() = 0;
    virtual void RegisterStreamables() = 0;
    virtual void SaveBinary() = 0;
    virtual void IsEqual() = 0;
    virtual void ProcessClone() = 0;
    virtual void PostLinkObject() = 0;
    virtual void StreamCanSkip() = 0;
    virtual void GetStreamableRTTI() = 0;
    virtual void GetBlockAllocationSize() = 0;
    virtual void GetGroup() = 0;
    virtual void SetGroup() = 0;
    virtual void IsNiControllerManager() = 0;
    virtual void SetSceneGraphObject() = 0;
    virtual void UpdateWorldData() = 0;
    virtual void Initialize() = 0;
    virtual void Convert() = 0;
    virtual void LockMotionImpl() = 0;
    virtual void CreateInstance() = 0;
    virtual void AddToWorld() = 0;
    virtual void RemoveFromWorld() = 0;
    virtual void SetCollisionFilterInfo() = 0;

    unsigned int m_uiRefCount;          // 0x8 (NiRefObject)
    NiAVObject* m_pkSceneObject;        // 0x10 (NiCollisionObject)
    unsigned short m_uFlags;            // 0x18 (bhkNPCollisionObjectBase)
    bhkPhysicsSystem* spSystem;         // 0x20
    unsigned int uiSystemBodyIdx;       // 0x28
};

class bhkNonSupportContactEvent;
class DamageImpactData;



// The engine's hash map with the PDB's layout (48 bytes): empty traits, policy and allocator bases, the
// scatter-table kernel at +0x8 and its entry table at +0x28. This function does not use it.
class BSTHashMapTraits {};
class BSTScatterTableTraits {};
class BSTScatterTableDefaultHashPolicy {};
class BSTScatterTableHeapAllocator {};

class BSTScatterTableKernel : public BSTScatterTableTraits, public BSTScatterTableDefaultHashPolicy
{
public:
    unsigned int uiSize;        // 0x4
    unsigned int uiFree;        // 0x8
    unsigned int uiLastFree;    // 0xc
    void* pTerminator;          // 0x10
};

class BSTScatterTableBase : public BSTScatterTableKernel, public BSTScatterTableHeapAllocator
{
public:
    void* pTable;               // 0x20
};

class BSTHashMap : public BSTHashMapTraits, public BSTScatterTableBase
{
};

class bhkCharacterController : public bhkNPCollisionObject,
                               public BSTEventSource<bhkCharacterMoveFinishEvent>,
                               public BSTEventSource<bhkNonSupportContactEvent>,
                               public BSTEventSource<bhkCharacterStateChangeEvent>
{
public:
    virtual float GetKeepDistanceImpl() = 0;
    virtual void InitPhysicsSystemImpl() = 0;
    virtual void GetPositionImpl(hkVector4f& position, bool a2) const = 0;
    virtual void SetPositionImpl() = 0;
    virtual void GetPredictedPositionImpl(hkVector4f& position, bool a2) const = 0;
    virtual void ClearPreviousStepCachedDataImpl() = 0;
    virtual void GetTransformImpl() = 0;
    virtual void SetTransformImpl() = 0;
    virtual void GetLinearVelocityImpl(hkVector4f& velocity) const = 0;
    virtual void SetLinearVelocityImpl() = 0;
    virtual void CheckPenetrationImpl() = 0;
    virtual void IntegrateStepImpl() = 0;
    virtual void FinishMoveImpl() = 0;
    virtual void CheckSupportImpl() = 0;
    virtual void SetWorldImpl() = 0;
    virtual void GetWorldImpl() = 0;
    virtual void GetBodyIdImpl() = 0;
    virtual void GetBodyImpl() = 0;
    virtual void SetShapeImpl() = 0;
    virtual void GetVDBAlpha() = 0;
    virtual void GetCurrentCollisionsImpl() = 0;
    virtual bool HasPhysicsStepSubscriptionsImpl() const = 0;

    void GetLinearVelocity(hkVector4f& velocity) const { GetLinearVelocityImpl(velocity); }

    void SetSupportBody(bhkNPCollisionObject* body);
    bool IsFlagSet(unsigned int flag) const { return (iFlags & flag) != 0; }
    void ClearFlag(unsigned int flag) { iFlags &= ~flag; }
    void MarkFlag(unsigned int flag) { iFlags |= flag; }
    void SetFlag(unsigned int flag, bool value) { if (value) iFlags |= flag; else iFlags &= ~flag; }

protected:
    void HoldCollisionObjectResources(BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>* deferredReleaseColObjs);
    bool IntegrateStep(BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>* deferredReleaseColObjs);

public:
    enum SHAPE_TYPES
    {
    };

    enum CHARACTER_SIZE
    {
    };

    hkVector4f ForwardVec;         // 0x140
    hkStepInfo StepInfo;           // 0x150
    hkVector4f OutVelocity;        // 0x160
    hkVector4f InitialVelocity;    // 0x170
    hkVector4f VelocityMod;        // 0x180
    hkVector4f Direction;          // 0x190
    hkVector4f RotCenter;          // 0x1a0
    hkVector4f PushDelta;          // 0x1b0
    hkVector4f FakeSupportStart;   // 0x1c0
    hkVector4f hkUp;               // 0x1d0
    hkVector4f hkSupportNorm;      // 0x1e0
    BSBound CollisionBound;        // 0x1f0
    BSBound BumperCollisionBound;  // 0x220
    NiPoint3 CachedLinearVelocity; // 0x250
    NiPoint3 RemainderDeltaWS;     // 0x25c
    bhkICharOrientationController* pOrientationCtrl; // 0x268
    hknpCharacterSurfaceInfo SurfaceInfo;            // 0x270
    hknpCharacterContext Context;                    // 0x2a0
    unsigned int iFlags;                             // 0x300
    hknpCharacterState::hknpCharacterStateType eWantState; // 0x304
    float fVelocityTime;                                   // 0x308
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
    float fSpeedPct;                                       // 0x34c
    unsigned int iPushCount;                               // 0x350
    SHAPE_TYPES eShapeType;                                // 0x354
    SHAPE_TYPES eSizedShapeType;                           // 0x358
    hkRefPtr<hknpShape> spShapes[2];                       // 0x360
    float fRadius;                                         // 0x370
    float fHeight;
    float fDestRadius;
    float fLODDistance;
    CHARACTER_SIZE eSize;                                  // 0x380
    unsigned int iPriority;
    int iSupportCount;
    bhkNPCollisionObject* spSupportBody;                   // 0x390
    float fBumpedForce;                                    // 0x398
    bhkNPCollisionObject* spBumpedBody;                    // 0x3a0
    bhkNPCollisionObject* spBumpedCharCollisionObject;     // 0x3a8
    BSTHashMap BumpedBodyIdExpirationM;                    // 0x3b0
    void* pUserData;                                       // 0x3e0
    BSTHashMap DamageImpacts;                              // 0x3e8
    float fMaxSlope;                                       // 0x418
    unsigned int eSupportMaterial;                         // 0x41c
    unsigned int eSupportLayer;                            // 0x420
    float fStepHeight;                                     // 0x424
    float StepHeightMod;                                   // 0x428
    float StepHeightModTimer;                              // 0x42c
    float fCastDepthC;                                     // 0x430
    unsigned int iNumCollisions;                           // 0x434
    unsigned int uiStickyCollisionGroup;                   // 0x438
    bool bAllSurfacesStopped;                              // 0x43c
    bool bStickyCollisions;
    bool bFakeSupport;
    bool bCalculatePitch;
    bool bUseBumper;                                       // 0x440
    bool bHasBumper;
    bool bInAirPreMove;
};


// src: PC_PDB_2019 0x141dc4350
class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController
{
public:
    void BeforeWholePhysicsUpdate(BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>* apDeferredReleaseColObjs);

    hkVector4f CachedPredictedPosition; // 0x460
};

static_assert(sizeof(bhkCharacterController) == 0x450, "bhkCharacterController layout");
static_assert(sizeof(hknpCharacterContext) == 0x60, "hknpCharacterContext layout");

void bhkCharProxyController::BeforeWholePhysicsUpdate(BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>* apDeferredReleaseColObjs)
{
    if (HasPhysicsStepSubscriptionsImpl())
    {
        HoldCollisionObjectResources(apDeferredReleaseColObjs);
        CachedPredictedPosition = g_vectorfConstants_33_m128_f32_0;
        InitialVelocity = OutVelocity;
        hkVector4f& outVelocity = OutVelocity;
        GetLinearVelocity(outVelocity);
        float linearVelocityScale = 69.99125f;
        float velocityX = outVelocity.getComponent(0).getReal();
        CachedLinearVelocity.x = velocityX * linearVelocityScale;
        CachedLinearVelocity.y = outVelocity.getComponent(1).getReal() * linearVelocityScale;
        CachedLinearVelocity.z = outVelocity.getComponent(2).getReal() * linearVelocityScale;
        ClearFlag(1u << 9);
        MarkFlag(1u << 16);
        pOrientationCtrl->UpdateSupportQueryLocationsImpl(*this);
        CheckSupportImpl();
        ClearFlag(1u << 16);
        bool bsupported = (SurfaceInfo.m_supportedState == hknpCharacterSurfaceInfo::SUPPORTED) && !bAllSurfacesStopped;
        pOrientationCtrl->UpdateSupportedImpl(bsupported);
        if (IsFlagSet(1u << 13))
        {
            if (!((bsupported || IsFlagSet(1u << 9)) && !(OutVelocity(2) <= 0.0f)))
            {
                ClearFlag(1u << 13);
            }
            else
            {
                hkSimdFloat32 outLength = outVelocity.length3();
                if (outLength.getReal() > 0.0f && bsupported && IsFlagSet(1u << 9) && !(fMaxSlope > hkSupportNorm(2)))
                {
                    hkVector4f scaledOutVelocity;
                    scaledOutVelocity.setMul(outVelocity, hkSimdFloat32(real_3f800000 / outLength.getReal()));
                    if (!(scaledOutVelocity.dot3(hkSupportNorm).getReal() > real_3d4ccccd))
                        ClearFlag(1u << 13);
                }
            }
            bsupported = false;
        }
        SetFlag(1u << 8, bsupported);
        if (!bsupported)
            SetSupportBody(0);
        ProfileMarkerBegin("Ttupdate character state");
        const hknpCharacterStateManager* stateManager = Context.m_stateManager;
        bhkCharacterState* state = static_cast<bhkCharacterState*>(stateManager->getState(Context.getState()));
        state->Update(*this);
        ProfileMarkerEnd();
        IntegrateStep(apDeferredReleaseColObjs);
        eWantState = (hknpCharacterState::hknpCharacterStateType)11;
    }
}
}   // namespace ns_bhkCharProxyController_BeforeWholePhysicsUpdate
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141dc4ae0  bshavok/bhkCharProxyController.cpp:1321
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_bhkCharProxyController_AfterWholePhysicsUpdate {
#define HKMASKALIGN_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkCharProxyController

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
extern const float fHk2BSScaleSC_bhkCharProxyController;

class hkMonitorStream {
public:
    struct TimerCommand {
        const char* commandAndMonitor;
        unsigned time0, time1;
    };
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    void timer(const char* name) {
        if (m_end < m_capacityMinus16) {
            TimerCommand* entry = reinterpret_cast<TimerCommand*>(m_end);
            entry->commandAndMonitor = name;
            entry->time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char*>(entry + 1);
        }
    }
};

static __forceinline float ToGameUnits(float component) {
    return component * fHk2BSScaleSC_bhkCharProxyController;
}

class bhkCharacterMoveFinishEvent {
public:
    NiPoint3 Position;

    explicit bhkCharacterMoveFinishEvent(const NiPoint3& pos) : Position(pos) {}
};

static inline void ConvertPosition(NiPoint3& Position, const hkVector4f& posHK) {
    Position.x = ToGameUnits(posHK.getComponent(0).getReal());
    Position.y = ToGameUnits(posHK.getComponent(1).getReal());
    Position.z = ToGameUnits(posHK.getComponent(2).getReal());
}

class bhkCharacterController;
class hknpCharacterProxyInternals {
public:
    void updatePhantom();
};
class hknpCharacterProxyListener : public hkReferencedObject {};
class hknpCharacterProxy {
public:
    char contactsAndListeners[0x38];
    class hknpWorld* m_world;
    hkTransformf m_transform;

    void setTransform(const hkTransformf& transform) {
        m_transform = transform;
        if (m_world)
            getInternals(this)->updatePhantom();
    }
protected:
    static hknpCharacterProxyInternals* getInternals(hknpCharacterProxy* proxy);
};
class bhkCharacterProxy {
public:
    char niObject[0x10];
    hknpCharacterProxy* spProxyNP;
};

class bhkNPCollisionObject {
public:
    struct Methods {
        void (*collisionMethods[51])();
        void (*GetPositionImpl)(const bhkCharacterController*, hkVector4f&, bool);
        void (*SetPositionImpl)(bhkCharacterController*, const hkVector4f&, bool, bool);
        void (*GetPredictedPositionImpl)(const bhkCharacterController*, hkVector4f&, bool);
        void (*motionMethods[16])();
        bool (*HasPhysicsStepSubscriptionsImpl)(const bhkCharacterController*);
    }* methods;
    char collisionState[0x30 - 8];
    bool GetTransform(hkTransformf& arTransf) const;
};
class bhkCharacterController : public bhkNPCollisionObject, public BSTEventSource<bhkCharacterMoveFinishEvent> {
public:
    char eventsAndMotion[0x300 - 0x88];
    unsigned iFlags;
    char controllerState[0x450 - 0x304];
    bool HasPhysicsStepSubscriptionsImpl() const {
        return methods->HasPhysicsStepSubscriptionsImpl(this);
    }
    void GetPositionImpl(hkVector4f& pos, bool center) const {
        methods->GetPositionImpl(this, pos, center);
    }
    void GetPredictedPositionImpl(hkVector4f& pos, bool center) const {
        methods->GetPredictedPositionImpl(this, pos, center);
    }
    bool CalculatePitchAndRoll();
    bool HasFlag(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
};
class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController {
public:
    hkVector4f CachedPredictedPosition;
    bhkCharacterProxy Proxy;
    void AfterWholePhysicsUpdate();
};

// The event source receives the move notification through its concrete specialization.
extern void BSTEventSource_bhkCharacterMoveFinishEvent_Notify(BSTEventSource<bhkCharacterMoveFinishEvent>* self, const bhkCharacterMoveFinishEvent& arEvent);

// src: PC_PDB_2019 0x141dc4ae0
void bhkCharProxyController::AfterWholePhysicsUpdate() {
    hkMonitorStream* stream = hkMonitorStream__m_instance.getData();
    stream->timer("TtProxy-AfterWholePhysicsUpdate");

    NiPoint3 position;
    if (HasPhysicsStepSubscriptionsImpl()) {
        hkVector4f posHK;
        GetPredictedPositionImpl(posHK, true);
        ConvertPosition(position, posHK);
        if (!HasFlag(22))
            CalculatePitchAndRoll();
    } else {
        hkTransformf bodyTransf;
        GetTransform(bodyTransf);
        Proxy.spProxyNP->setTransform(bodyTransf);

        hkVector4f posHK;
        GetPositionImpl(posHK, true);
        ConvertPosition(position, posHK);
    }
    BSTEventSource_bhkCharacterMoveFinishEvent_Notify(this, bhkCharacterMoveFinishEvent(position));
    stream->timer("Et");
}
}   // namespace ns_bhkCharProxyController_AfterWholePhysicsUpdate
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
