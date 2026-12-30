// Functions of bshavok/bhkCharRigidBodyController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "stddef.h"
#include "types/hknpCharacterRigidBodyListener.h"
#include "hknpCollisionTypes.h"

// @f4 0x141dcb240  bshavok/bhkCharRigidBodyController.cpp:199
#pragma push_macro("VSLOT")
namespace ns_bhkCharRigidBodyController_GetPositionImpl {
struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
};

// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld
{
public:
    void hknpBSWorld_markForWrite();   // markForWrite
    void markForRead();   // markForRead
    void hknpBSWorld_unmarkForWrite();   // unmarkForWrite
    void hknpBSWorld_unmarkForRead();   // unmarkForRead
};

class bhkWorld
{
public:
    hkUint8 pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dc7b90)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->markForRead();
        else
            pWorld->hknpBSWorld_markForWrite();
    }

    bhkWorldLock(bhkWorld* apWorld, LockType aeType) : eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                    Lock();
            }
            else
                pWorld = 0;
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->hknpBSWorld_unmarkForRead();
            else
                pWorld->hknpBSWorld_unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class hknpCharacterRigidBody : public hkReferencedObject
{
public:
    hknpBodyId m_bodyId;   // 10
};

class bhkCharacterRigidBody
{
public:
    void* vtbl;                                   // 00
    hkUint8 pad08[0x10 - 0x08];
    hknpCharacterRigidBody* pCharacterRigidBody;  // 10
};

#define VSLOT(n) virtual void VirtualSlot##n();

class bhkCharRigidBodyController
{
public:
    VSLOT(00) VSLOT(01) VSLOT(02) VSLOT(03) VSLOT(04) VSLOT(05) VSLOT(06) VSLOT(07) VSLOT(08) VSLOT(09)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50)
    virtual void GetPositionImpl(hkVector4f& arPos, bool abApplyCenterOffset) const;   // slot 51 (+0x198)
    VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    VSLOT(60) VSLOT(61) VSLOT(62) VSLOT(63)
    virtual bhkWorld* GetbhkWorld() const;                // slot 64 (+0x200)
    VSLOT(65)
    virtual const hkTransformf& GetTransform() const;     // slot 66 (+0x210)

    hkUint8 pad008[0x1a0 - 0x8];
    hkVector4f kCenterOffset;                    // 1A0
    hkUint8 pad1b0[0x460 - 0x1b0];
    bhkCharacterRigidBody CharRigidBody;         // 460
};
static_assert(offsetof(bhkCharRigidBodyController, kCenterOffset) == 0x1a0, "controller center");
static_assert(offsetof(bhkCharRigidBodyController, CharRigidBody.pCharacterRigidBody) == 0x470, "controller body");

// src: PC_PDB_2019 0x141dcb240
void bhkCharRigidBodyController::GetPositionImpl(hkVector4f& arPos, bool abApplyCenterOffset) const
{
    if (CharRigidBody.pCharacterRigidBody && CharRigidBody.pCharacterRigidBody->m_bodyId.m_serialAndIndex != 0x7fffffff)
    {
        hkVector4f cntr = hkVector4f::getZero();
        bhkWorldLock lock(GetbhkWorld(), bhkWorldLock::kRead);
        hkTransformf curRbTransf;
        curRbTransf = GetTransform();
        if (abApplyCenterOffset)
            cntr.setRotatedDir(curRbTransf.getRotation(), kCenterOffset);
        arPos.setSub(curRbTransf.getTranslation(), cntr);
    }
    else
        arPos = hkVector4f::getZero();
}
}   // namespace ns_bhkCharRigidBodyController_GetPositionImpl
#pragma pop_macro("VSLOT")

// @f4 0x141dcbb40  bshavok/bhkCharRigidBodyController.cpp:455
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_bhkCharRigidBodyController_RotateImpl {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;       // thread is inside a physics step
extern float bhkWorld_fPhysicsUpdateTimeS;                         // frame delta time

class bhkWorld;
class hknpBSWorld {
public:
    char worldState[0x6d0];
    bhkWorld* pOwner;
};
class bhkWorld {
public:
    char worldState[0x60];
    hknpBSWorld* world;
};

extern void hknpBSWorld_markForWrite(hknpBSWorld const* self) throw();
extern void hknpBSWorld_unmarkForRead(hknpBSWorld const* self) throw();
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld const* self) throw();

struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld* world;
    Mode mode;
    WorldLock(bhkWorld* owner) : mode(Write)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            world = owner ? owner->world : 0;
            if (world)
                hknpBSWorld_markForWrite(world);
        } else {
            mode = None;
            world = 0;
        }
    }
    ~WorldLock()
    {
        if (world) {
            if (mode == Read)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};

class hknpCharacterRigidBody {
public:
    void setAngularVelocity(const hkVector4f& newAVel) throw();
};

class bhkCharacterRigidBody {
public:
    char pad0[0x10];
    hknpCharacterRigidBody* m_character;
    char pad1[0x20 - 0x18];
};

class bhkCharacterController {
public:
    virtual void v0();  virtual void DeleteThis();  virtual void GetRTTI();  virtual void v3();  virtual void v4();
    virtual void IsSwitchNode();  virtual void IsFadeNode();  virtual void IsMultiBoundNode();  virtual void IsGeometry();  virtual void IsTriStrips();
    virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables();
    virtual void SaveBinary(); virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip();
    virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void SetSceneGraphObject(); virtual void UpdateWorldData(); virtual void Initialize(); virtual void Convert(); virtual void LockMotionImpl();
    virtual void CreateInstance(); virtual void AddToWorld(); virtual void RemoveFromWorld(); virtual void SetCollisionFilterInfo(); virtual void GetKeepDistanceImpl();
    virtual void InitPhysicsSystemImpl(); virtual void GetPositionImpl(); virtual void SetPositionImpl(); virtual void GetPredictedPositionImpl(); virtual void ClearPreviousStepCachedDataImpl();
    virtual void GetTransform(hkTransformf& arTransf) const throw();
    virtual void SetTransformImpl(); virtual void GetLinearVelocityImpl(); virtual void SetLinearVelocityImpl(); virtual void CheckPenetrationImpl(); virtual void IntegrateStepImpl();
    virtual void FinishMoveImpl(); virtual void CheckSupportImpl(); virtual void SetWorldImpl();
    virtual bhkWorld* GetbhkWorld() const throw();

    void SetTransform(const hkTransformf& arTransformC) throw();

    char pad0[0x300 - 8];
    unsigned int uiFlags;
    bool IsWarping() const { return (uiFlags >> 17) & 1; }
    char pad1[0x450 - 0x304];
};


class bhkCharRigidBodyController : public bhkCharacterController, public hknpCharacterRigidBodyListener {
private:
    virtual void RotateImpl(const hkTransformf& arTransf, bool abForceWarp);
public:
    bhkCharacterRigidBody CharRigidBody;
};

// src: PC_PDB_2019 0x141dcbb40
void bhkCharRigidBodyController::RotateImpl(const hkTransformf& arTransf, bool abForceWarp)
{
    WorldLock lock(GetbhkWorld());
    const float fDelta = bhkWorld_fPhysicsUpdateTimeS;
    bhkWorld* pWorld = GetbhkWorld();
    if (fDelta > 0.0f && pWorld && !IsWarping() && !abForceWarp) {
        hkTransformf prevTransf;
        GetTransform(prevTransf);
        hkQuaternionf oldRotation;
        oldRotation.set(prevTransf.getRotation());
        hkQuaternionf newRotation;
        newRotation.set(arTransf.getRotation());
        hkQuaternionf invOld;
        invOld.setInverse(oldRotation);
        hkQuaternionf diffR;
        diffR.setMul(newRotation, invOld);
        diffR.normalize();
        hkVector4f nav = hkVector4f::getZero();
        const hkReal angle = diffR.getAngle();
        if (angle > 0.001f) {
            diffR.getAxis(nav);
            nav.mul(hkSimdFloat32(angle / fDelta));
        }
        CharRigidBody.m_character->setAngularVelocity(nav);
    } else {
        SetTransform(arTransf);
    }
}
}   // namespace ns_bhkCharRigidBodyController_RotateImpl
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141dc9ab0  bshavok/bhkCharRigidBodyController.cpp:81
namespace ns_bhkCharRigidBodyController_dtor {
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;


class hknpCharacterRigidBodyListener : public hkReferencedObject
{
public:
    virtual ~hknpCharacterRigidBodyListener() {}
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    uint64_t m_accessState;
    uint64_t m_lockWord;
};

class hknpBodyManager
{
public:
    void clearAllPropertiesFromBody(hknpBodyId id);

    uint64_t m_bodiesData;
    uint64_t m_bodiesSizeAndCap;
    uint64_t m_bodyProperties;
    uint64_t m_bodyPropertiesCap;
};

class bhkWorld;

struct hknpWorldBlock64
{
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    uint64_t f3;
    uint64_t f4;
    uint64_t f5;
    uint64_t f6;
    uint64_t f7;
};

struct hknpWorldSubsystems
{
    hknpWorldBlock64 motionManager0;
    hknpWorldBlock64 motionManager1;
    hknpWorldBlock64 motionManager2;
    hknpWorldBlock64 motionManager3;
    hknpWorldBlock64 constraintManager0;
    hknpWorldBlock64 constraintManager1;
    hknpWorldBlock64 constraintManager2;
    hknpWorldBlock64 constraintManager3;
    hknpWorldBlock64 broadPhase0;
    hknpWorldBlock64 broadPhase1;
    hknpWorldBlock64 broadPhase2;
    hknpWorldBlock64 broadPhase3;
    hknpWorldBlock64 simulation0;
    hknpWorldBlock64 simulation1;
    hknpWorldBlock64 simulation2;
    hknpWorldBlock64 simulation3;
    hknpWorldBlock64 solver0;
    hknpWorldBlock64 solver1;
    hknpWorldBlock64 solver2;
    hknpWorldBlock64 solver3;
    hknpWorldBlock64 dispatcher0;
    hknpWorldBlock64 dispatcher1;
    hknpWorldBlock64 dispatcher2;
    hknpWorldBlock64 dispatcher3;
    hknpWorldBlock64 eventDispatcher;
    uint64_t worldFlag0;
    uint64_t worldFlag1;
    uint64_t worldFlag2;
    uint64_t worldFlag3;
};

class hknpWorld
{
public:
    uint64_t vftable;
    uint64_t refCountAndSize;
    hknpBodyManager m_bodyManager;
    hknpWorldSubsystems m_subsystems;
    hknpThreadSafetyCheck m_threadSafetyCheck;
    uint64_t worldTail0;
    uint64_t worldTail1;
    uint64_t worldTail2;
    uint64_t worldTail3;
    uint64_t worldTail4;
    uint64_t worldTail5;
    uint64_t m_userData;

    void clearAllPropertiesFromBody(hknpBodyId id)
    {
        m_threadSafetyCheck.acquireWriteAccess();
        m_bodyManager.clearAllPropertiesFromBody(id);
        m_threadSafetyCheck.releaseWriteAccess();
    }
};

class hknpBSWorld : public hknpWorld
{
public:
    bhkWorld* GetBhkWorld() const { return reinterpret_cast<bhkWorld*>(m_userData); }
};

extern "C" void hknpBSWorld_markForWrite(hknpWorld* apWorld);
extern "C" void hknpBSWorld_unmarkForWrite(hknpWorld* apWorld);
extern "C" void hknpBSWorld_unmarkForRead(hknpWorld* apWorld);

struct WorldReadLock
{
    enum Mode { kWrite = 0, kRead = 1, kNone = 2 };
    hknpWorld* pWorld;
    int32_t iMode;

    void Enter(hknpWorld* apWorld)
    {
        iMode = kRead;
        pWorld = apWorld;
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            hknpBSWorld_markForWrite(apWorld);
        }
        else
        {
            pWorld = 0;
            iMode = kNone;
        }
    }

    void Leave()
    {
        if (pWorld)
        {
            if (iMode == kWrite)
                hknpBSWorld_unmarkForRead(pWorld);
            else
                hknpBSWorld_unmarkForWrite(pWorld);
        }
    }
};

class hknpCharacterRigidBody
{
public:
    uint64_t vftable;
    uint64_t refCountAndSize;
    uint64_t rigidBodyPtr;
    uint64_t listenerPtr;
    hknpWorld* m_world;

    void setListener(hknpCharacterRigidBodyListener* apListener);
};

struct bhkCharacterControllerState
{
    hknpWorldBlock64 state0;
    hknpWorldBlock64 state1;
    hknpWorldBlock64 state2;
    hknpWorldBlock64 state3;
    hknpWorldBlock64 state4;
    hknpWorldBlock64 state5;
    hknpWorldBlock64 state6;
    hknpWorldBlock64 state7;
    hknpWorldBlock64 state8;
    hknpWorldBlock64 state9;
    hknpWorldBlock64 state10;
    hknpWorldBlock64 state11;
    hknpWorldBlock64 state12;
    hknpWorldBlock64 state13;
    hknpWorldBlock64 state14;
    hknpWorldBlock64 state15;
    hknpWorldBlock64 state16;
    uint64_t tail0;
};

class bhkCharacterController
{
public:
    virtual ~bhkCharacterController();
    virtual void DeleteThis(); virtual void GetRTTI(); virtual void v03();
    virtual void v04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary();
    virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void SetSceneGraphObject(); virtual void UpdateWorldData(); virtual void Initialize(); virtual void Convert();
    virtual void LockMotionImpl(); virtual void CreateInstance(); virtual void AddToWorld(); virtual void RemoveFromWorld();
    virtual void SetCollisionFilterInfo(); virtual void GetKeepDistanceImpl(); virtual void InitPhysicsSystemImpl(); virtual void GetPositionImpl();
    virtual void SetPositionImpl(); virtual void GetPredictedPositionImpl(); virtual void ClearPreviousStepCachedDataImpl(); virtual void GetTransformImpl();
    virtual void SetTransformImpl(); virtual void GetLinearVelocityImpl(); virtual void SetLinearVelocityImpl(); virtual void CheckPenetrationImpl();
    virtual void IntegrateStepImpl(); virtual void FinishMoveImpl(); virtual void CheckSupportImpl(); virtual void SetWorldImpl();
    virtual void GetWorldImpl();
    virtual hknpBodyId GetBodyId() const;

    bhkCharacterControllerState m_state;

    hknpBodyId GetBodyIdVirtual() const { return GetBodyId(); }
};

class bhkWorld
{
public:
    uint64_t vftable;
    uint64_t refCount;
    uint64_t worldHeader0;
    uint64_t worldHeader1;
    uint64_t worldHeader2;
    uint64_t worldHeader3;
    uint64_t worldHeader4;
    uint64_t worldHeader5;
    uint64_t worldHeader6;
    uint64_t worldHeader7;
    uint64_t worldHeader8;
    uint64_t worldHeader9;
    hknpWorld* pHknpWorld;

    bool UnregisterCharacterForNextUpdate(bhkCharacterController& arController);
};

class bhkCharacterRigidBody
{
public:
    virtual ~bhkCharacterRigidBody();
    uint64_t refCount;
    hknpCharacterRigidBody* pRigidBody;
    uint64_t rigidBodyTail;
};

class bhkCharacterPointCollector
{
public:
    virtual ~bhkCharacterPointCollector();
};

class bhkCharRigidBodyController
    : public bhkCharacterController
    , public hknpCharacterRigidBodyListener
{
public:
    bhkCharacterRigidBody CharRigidBody;
    bhkCharacterPointCollector PointCollector;

    virtual ~bhkCharRigidBodyController();
};

// src: PC_PDB_2019 0x141dc9ab0
bhkCharRigidBodyController::~bhkCharRigidBodyController()
{
    hknpCharacterRigidBody* pBody = CharRigidBody.pRigidBody;
    hknpBSWorld* pBS = static_cast<hknpBSWorld*>(pBody->m_world);
    bhkWorld* pBhkWorld = pBS ? pBS->GetBhkWorld() : 0;
    if (pBhkWorld)
    {
        pBody->setListener(0);
        hknpWorld* pWorld = pBhkWorld->pHknpWorld;
        if (pWorld)
        {
            WorldReadLock lock;
            lock.Enter(pWorld);
            pWorld->clearAllPropertiesFromBody(GetBodyIdVirtual());
            lock.Leave();
        }
        pBhkWorld->UnregisterCharacterForNextUpdate(*this);
    }
}
}   // namespace ns_bhkCharRigidBodyController_dtor
