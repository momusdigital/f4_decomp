// Functions of bshavok/bhkNPCollisionObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiRefObject.h"
#include "NiObject.h"
#include <type_traits>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "types/NiCloningProcess.h"
#include "types/bhkPhysicsSystem.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpPhysicsSystem.h"
#include "types/NiCollisionObject.h"
#include "types/bhkNPCollisionObjectBase.h"

// @f4 0x141d7e7d0  bshavok/bhkNPCollisionObject.cpp:145
namespace ns_bhkNPCollisionObject_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


enum MEM_CONTEXT : int
{
    kCollision = 0x41
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};


class NiCollisionObject : public NiObject
{
protected:
    __declspec(nothrow) NiCollisionObject();
    char collisionData[8];
};

struct FlagsBase
{
    FlagsBase() : m_uFlags(0) {}
    unsigned short m_uFlags;
};

class bhkNPCollisionObject : public NiCollisionObject, public FlagsBase
{
public:
    bhkNPCollisionObject() : spSystem(nullptr), uiSystemBodyIdx(0xffffffff) {}
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    void CopyMembers(bhkNPCollisionObject* clone, NiCloningProcess& arCloneData);

    char pad[6];
    bhkPhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d7e7d0
NiObject* bhkNPCollisionObject::CreateClone(NiCloningProcess& arCloneData)
{
    AutoMemContext context(kCollision);
    bhkNPCollisionObject* clone = new bhkNPCollisionObject;
    CopyMembers(clone, arCloneData);
    return clone;
}
}   // namespace ns_bhkNPCollisionObject_CreateClone

// @f4 0x141d7ebe0  bshavok/bhkNPCollisionObject.cpp:420
namespace ns_bhkNPCollisionObject_SetMotionType {
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyId>
{
    explicit hknpBodyId(int id) : hkHandle(id) {}

    static hknpBodyId invalid() { return hknpBodyId(InvalidValue); }
};


struct hknpMotionPropertiesId
{
    enum Preset
    {
        STATIC,
        DYNAMIC,
        KEYFRAMED
    };
};


struct hknpBodyCinfo
{
    hknpBodyCinfo();

    const hknpShape* m_shape;
    hknpBodyId m_reservedBodyId;
    hknpMotionId m_motionId;
    unsigned char m_collisionSettings[0x10];
    hkStringPtr m_name;
    unsigned __int64 m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    unsigned char m_activationSettings[8];
    hkRefPtr<hkReferencedObject> m_localFrame;
};

struct hknpMotionCinfo
{
    hknpMotionCinfo();
    void initializeAsKeyFramed(const hknpBodyCinfo* bodies, int numBodies);

    unsigned char m_properties[4];
    float m_inverseMass;
    unsigned char m_limits[0x18];
    hkVector4f m_inverseInertia;
    hkVector4f m_centerOfMassWorld;
    hkQuaternionf m_orientation;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
};

class hknpBody
{
public:
    enum Flags
    {
        IS_STATIC = 1,
        IS_KEYFRAMED = 4
    };

    hkTransformf m_transform;
    hkUint32 m_flags;
    unsigned char m_materialAndQuality[4];
    const hknpShape* m_shape;
    unsigned char m_broadPhaseState[0x14];
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned char m_remainingBodyState[0x24];
};

struct hknpMotion
{
    unsigned char m_massAndTransform[0x28];
    hknpBodyId m_firstAttachedBodyId;
    unsigned char m_remainingMotionState[0x54];
};


class hknpScopedReadAccess
{
public:
    explicit hknpScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpScopedReadAccess() { m_check.releaseReadAccess(); }

private:
    hknpScopedReadAccess(const hknpScopedReadAccess&);
    hknpScopedReadAccess& operator=(const hknpScopedReadAccess&);

    hknpThreadSafetyCheck& m_check;
};

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_CACHES
    };

    enum RebuildMassPropertiesMode
    {
        REBUILD_MASS_PROPERTIES_NOW
    };

    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        const int bodyIndex = static_cast<int>(bodyId.value());
        const hknpScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_bodies[bodyIndex];
    }

    const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        const hknpScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_motions[motionId.value()];
    }

    void rebuildMotionMassProperties(hknpMotionId motionId, RebuildMassPropertiesMode mode);

    unsigned char m_worldBase[0x20];
    hkArrayBase<hknpBody> m_bodies;
    unsigned char m_bodyManagerState[0xb0];
    hkArrayBase<hknpMotion> m_motions;
    unsigned char m_worldState[0x5a0];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpBSWorld : public hknpWorld
{
public:
    hknpMotionId createMotion(const hknpMotionCinfo& motionInfo);
    void setBodyMotion(hknpBodyId bodyId, hknpMotionId motionId, RebuildCachesMode mode);
    void setBodyKeyframed(hknpBodyId bodyId, RebuildCachesMode mode);
    void setBodyStatic(hknpBodyId bodyId, RebuildCachesMode mode);
    void setBodyMass(hknpBodyId bodyId, float mass);
};

class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int bodyIndex) const;
    const hknpMotionCinfo& GetMotionCinfo(unsigned int motionIndex) const;
    const hknpBSWorld* getWorld() const;
    hknpBSWorld* accessWorld();
};

const hknpBodyCinfo& bhkPhysicsSystem_GetBodyCinfo(const bhkPhysicsSystem* system, unsigned int bodyIndex);

namespace bhkUtilFunctions
{
    float ComputeAttachedBodySystemMass(const hknpBSWorld& world, hknpBodyId bodyId);
}

class bhkNPCollisionObject
{
public:
    void SetMotionType(hknpMotionPropertiesId::Preset motionType) const;

private:
    unsigned char m_collisionObjectBase[0x20];
    bhkPhysicsSystem* m_physicsSystem;
    unsigned int m_bodyIndex;
};

static_assert(sizeof(hknpBodyCinfo) == 0x60, "hknpBodyCinfo layout");
static_assert(sizeof(hknpMotionCinfo) == 0x70, "hknpMotionCinfo layout");
static_assert(sizeof(hknpBody) == 0x90, "hknpBody layout");
static_assert(sizeof(hknpMotion) == 0x80, "hknpMotion layout");
static_assert(offsetof(hknpWorld, m_threadSafetyCheck) == 0x690, "hknpWorld layout");

// src: shared symbols
void bhkNPCollisionObject::SetMotionType(hknpMotionPropertiesId::Preset aeType) const
{
    const bhkPhysicsSystem* const system = m_physicsSystem;
    const hknpBodyId bodyId = system ? system->GetBodyId(m_bodyIndex) : hknpBodyId::invalid();
    if (!bodyId.isValid()) {
        return;
    }

    const hknpBSWorld& world = *m_physicsSystem->getWorld();
    const hknpBody& body = world.getBody(bodyId);
    if (aeType == hknpMotionPropertiesId::KEYFRAMED) {
        if (body.m_flags & hknpBody::IS_KEYFRAMED) {
            return;
        }
        if (body.m_flags & hknpBody::IS_STATIC) {
            hknpMotionCinfo keyframedMotion;
            {
                hknpBodyCinfo bodyInfo;
                bodyInfo.m_shape = body.m_shape;
                bodyInfo.m_position = body.m_transform.getTranslation();
                bodyInfo.m_orientation.set(body.m_transform.getRotation());
                keyframedMotion.initializeAsKeyFramed(&bodyInfo, 1);
            }
            const hknpMotionId motionId = m_physicsSystem->accessWorld()->createMotion(keyframedMotion);
            m_physicsSystem->accessWorld()->setBodyMotion(bodyId, motionId, hknpWorld::REBUILD_CACHES);
        } else {
            m_physicsSystem->accessWorld()->setBodyKeyframed(bodyId, hknpWorld::REBUILD_CACHES);
        }
        return;
    }

    if (aeType == hknpMotionPropertiesId::DYNAMIC) {
        if (!(body.m_flags & (hknpBody::IS_STATIC | hknpBody::IS_KEYFRAMED))) {
            return;
        }
        const hknpMotionId originalMotionId = bhkPhysicsSystem_GetBodyCinfo(m_physicsSystem, m_bodyIndex).m_motionId;
        if (!originalMotionId.isValid()) {
            return;
        }
        const float inverseMass = m_physicsSystem->GetMotionCinfo(originalMotionId.value()).m_inverseMass;
        if (!(inverseMass > 0.0f)) {
            return;
        }
        if (body.m_flags & hknpBody::IS_KEYFRAMED) {
            const hknpMotionId motionId = body.m_motionId;
            const hknpBSWorld& motionWorld = *m_physicsSystem->getWorld();
            const hknpMotion& motion = motionWorld.getMotion(motionId);
            if (motion.m_firstAttachedBodyId != bodyId) {
                return;
            }
            float mass;
            if (body.m_nextAttachedBodyId != bodyId && body.m_nextAttachedBodyId.isValid()) {
                mass = bhkUtilFunctions::ComputeAttachedBodySystemMass(*m_physicsSystem->getWorld(), bodyId);
                m_physicsSystem->accessWorld()->setBodyMass(bodyId, mass);
                m_physicsSystem->accessWorld()->rebuildMotionMassProperties(
                    body.m_motionId, hknpWorld::REBUILD_MASS_PROPERTIES_NOW);
            } else {
                mass = 1.0f / inverseMass;
            }
            m_physicsSystem->accessWorld()->setBodyMass(bodyId, mass);
        } else {
            bhkPhysicsSystem* const system = m_physicsSystem;
            const hknpMotionCinfo& originalMotion = system->GetMotionCinfo(originalMotionId.value());
            hknpBSWorld* const writableWorld = system->accessWorld();
            const hknpMotionId motionId = writableWorld->createMotion(originalMotion);
            m_physicsSystem->accessWorld()->setBodyMotion(bodyId, motionId, hknpWorld::REBUILD_CACHES);
        }
        return;
    }

    if (aeType == hknpMotionPropertiesId::STATIC && !(body.m_flags & hknpBody::IS_STATIC)) {
        m_physicsSystem->accessWorld()->setBodyStatic(bodyId, hknpWorld::REBUILD_CACHES);
    }
}
}   // namespace ns_bhkNPCollisionObject_SetMotionType

// @f4 0x141d7f060  bshavok/bhkNPCollisionObject.cpp:36
namespace ns_bhkNPCollisionObject_dtor {



class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    hkUint8 m_data[0x28];
};

struct WriteScope
{
    WriteScope(hknpThreadSafetyCheck* apCheck) : m_pCheck(apCheck) { m_pCheck->acquireWriteAccess(); }
    ~WriteScope() { m_pCheck->releaseWriteAccess(); }
    hknpThreadSafetyCheck* m_pCheck;
};

// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld : public hkReferencedObject
{
public:
    __forceinline hknpBody& accessBody(hknpBodyId bodyId)
    {
        WriteScope scope(&m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    void markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead

    hkUint8 pad010[0x20 - 0x10];
    hkArray<hknpBody> m_bodies;                 // 20
    hkUint8 pad030[0x690 - 0x30];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 690
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141d993f0)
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
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->markForWrite();
    }

    bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                Lock();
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
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class hknpPhysicsSystemData;
class bhkPhysicsSystem : public NiRefObject
{
public:
    hknpBodyId GetBodyId(unsigned int auiIndex) const;
    hknpBSWorld* accessWorld();

    hknpPhysicsSystemData* pad10;     // 10
    hknpPhysicsSystem* pSystem;   // 18
};




class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    virtual ~bhkNPCollisionObject();

    NiPointer<bhkPhysicsSystem> spSystem;   // 20
    unsigned int uiSystemBodyIdx;           // 28
};

// src: PC_PDB_2019 0x141d7f060
bhkNPCollisionObject::~bhkNPCollisionObject()
{
    if (spSystem && spSystem->pSystem && spSystem->GetBodyId(uiSystemBodyIdx).isValid())
    {
        hkRefPtr<hknpBSWorld> spWorld;
        {
            bhkWorldLock lock(spSystem->accessWorld(), bhkWorldLock::kWrite);
            spWorld = spSystem->accessWorld();
            spSystem->accessWorld()->accessBody(spSystem->GetBodyId(uiSystemBodyIdx)).m_userData = 0;
            spSystem = 0;
        }
    }
}
}   // namespace ns_bhkNPCollisionObject_dtor

// @f4 0x141d7ffc0  bshavok/bhkNPCollisionObject.cpp:824
#pragma push_macro("g_vectorfConstants")
namespace ns_bhkNPCollisionObject_ApplyHardKeyframe {
#define g_vectorfConstants g_vectorfConstants_2

extern __declspec(thread) unsigned etMemContextS;

struct hknpMotionPropertiesLibrary {
    char m_signals[40];
    hkArray<hknpMotionProperties> m_entries;
    const hknpMotionProperties& getEntry(hknpMotionPropertiesId id) const { return m_entries[id.value()]; }
};
struct ReadAccess {
    hknpThreadSafetyCheck& m_owner;
    ReadAccess(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
    ~ReadAccess() { m_owner.releaseReadAccess(); }
};
struct hknpBodyManager {
    hknpWorld* m_world;
    void* m_motionManager;
    hkArray<hknpBody> m_bodies;
    char m_state[168];
};
struct hknpMotionManager {
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion> m_motions;
};
struct hknpWorld {
    char m_referenceObject[16];
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    char m_simulationState[1248];
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;
    char m_worldSettings[184];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody& getBody(hknpBodyId id) const {
        ReadAccess read(m_threadSafetyCheck);
        const hknpBody& body = m_bodyManager.m_bodies[int(id.value())];
        return body;
    }
    __forceinline const hknpMotion& getMotion(hknpMotionId id) const {
        ReadAccess read(m_threadSafetyCheck);
        const hknpMotion& motion = m_motionManager.m_motions[int(id.value())];
        return motion;
    }
    __forceinline hknpMotionPropertiesLibrary* getMotionPropertiesLibrary() const {
        ReadAccess read(m_threadSafetyCheck);
        hknpMotionPropertiesLibrary* library = m_motionPropertiesLibrary;
        return library;
    }
    void computeHardKeyFrame(hknpBodyId, const hkVector4f&, const hkQuaternionf&, float, hkVector4f&, hkVector4f&) const;
};
namespace hknpActivationBehavior { enum Enum { KEEP, ACTIVATE }; }
class hknpBSWorld : public hknpWorld {
public:
    void setBodyTransform(hknpBodyId, const hkTransformf&, hknpActivationBehavior::Enum);
    void setBodyVelocity(hknpBodyId, const hkVector4f&, const hkVector4f&);
};
class bhkPhysicsSystem {
public:
    const hknpBSWorld *getWorld() const;
    hknpBSWorld *accessWorld();
    hknpBodyId GetBodyId(unsigned) const;
};
class bhkNPCollisionObject {
public:
    char collisionObjectState[0x20];
    bhkPhysicsSystem *spSystem;
    unsigned uiSystemBodyIdx;
    hknpBodyId GetBodyId() const {
        return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(0x7fffffff);
    }
    bool ApplyHardKeyframe(const hkTransformf&, float);
};
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
};
// src: PC_PDB_2019 0x141d7ffc0
bool bhkNPCollisionObject::ApplyHardKeyframe(const hkTransformf& arTransf, float afDeltaTime) {
    MemoryContext context(0x41);
    bool applied = false;
    if (spSystem->getWorld() && afDeltaTime > 0.0f) {
        hkQuaternionf rot;
        rot.set(arTransf.getRotation());
        const hknpBody& body = spSystem->getWorld()->getBody(GetBodyId());
        const hknpMotion& motion = spSystem->getWorld()->getMotion(body.m_motionId);
        const hknpMotionProperties& properties = spSystem->getWorld()->getMotionPropertiesLibrary()->getEntry(motion.m_motionPropertiesId);
        hkVector4f linVel, angVel;
        spSystem->accessWorld()->computeHardKeyFrame(body.m_id, arTransf.getTranslation(), rot, afDeltaTime, linVel, angVel);
        if (linVel.lengthSquared<3>().isGreater(hkSimdFloat32::convert(_mm_set1_ps(properties.m_maxLinearSpeed * properties.m_maxLinearSpeed))) ||
            angVel.lengthSquared<3>().isGreater(hkSimdFloat32::convert(_mm_set1_ps(properties.m_maxAngularSpeed * properties.m_maxAngularSpeed)))) {
            spSystem->accessWorld()->setBodyTransform(body.m_id, arTransf, hknpActivationBehavior::ACTIVATE);
            spSystem->accessWorld()->setBodyVelocity(body.m_id, hkVector4f::getZero(), hkVector4f::getZero());
        } else {
            spSystem->accessWorld()->setBodyVelocity(body.m_id, linVel, angVel);
        }
        applied = true;
    }
    return applied;
}
}   // namespace ns_bhkNPCollisionObject_ApplyHardKeyframe
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141d80260  bshavok/bhkNPCollisionObject.cpp:762
namespace ns_bhkNPCollisionObject_GetTransform {
class bhkPhysicsSystem;
class hknpBSWorld;



// src: PC_PDB_2019 0x14001f890
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyId>
{
    hknpBodyId() : hkHandle(InvalidValue) {}
};

// src: PC_PDB_2019 0x1414b2500
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess(); // src: PC_PDB_2019 0x1414b2640

    // src: reasoned name for the read access guard
    class ScopedReadAccess
    {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };
};


// src: PC_PDB_2019 0x14063acc0
class hknpWorld
{
public:
    __forceinline const hkTransformf& getBodyTransform(hknpBodyId id) const // src: PC_PDB_2019 0x14063acc0
    {
        hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return getBody(id).m_transform;
    }

private:
    __forceinline const hknpBody& getBody(hknpBodyId id) const // src: PC_PDB_2019 0x140067ee0
    {
        hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_bodies[static_cast<int>(id.value())];
    }

    // src: reasoned names for the body buffer and surrounding world state
    std::aligned_storage<0x20, 8>::type m_worldHeader;
    hkArray<hknpBody> m_bodies;
    std::aligned_storage<0x660, 8>::type m_worldState;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x141d83de0
class hknpBSWorld : public hknpWorld
{
};

// src: PC_PDB_2019 0x141d83de0
class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;
    hknpBodyId GetBodyId(unsigned int index) const; // src: PC_PDB_2019 0x141d83d10
};

// src: PC_PDB_2019 0x141d80260
class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    bool GetTransform(hkTransformf& arTransf) const;

private:
    hknpBodyId GetBodyId() const // src: PC_PDB_2019 0x141d7f7c0
    {
        return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId();
    }

    NiPointer<bhkPhysicsSystem> spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d80260
bool bhkNPCollisionObject::GetTransform(hkTransformf& arTransf) const
{
    bool transformed = false;
    if (spSystem->getWorld()) {
        const hknpBodyId bodyId = GetBodyId();
        const hknpWorld* world = spSystem->getWorld();
        arTransf = world->getBodyTransform(bodyId);
        transformed = true;
    }
    return transformed;
}
}   // namespace ns_bhkNPCollisionObject_GetTransform

// @f4 0x141d81170  bshavok/bhkNPCollisionObject.cpp:67
namespace ns_bhkNPCollisionObject_UpdateWorldData {
// Scene-graph side (NetImmerse). Layouts as used by this function.
class NiUpdateData {
public:
    float fTime;
    class NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class __declspec(align(16)) NiMatrix3 {
public:
    __m128 entry[3];
};

class __declspec(align(16)) NiTransform {
public:
    NiMatrix3 m_Rotate;    // 00
    NiPoint3 m_Translate;  // 30
    float m_fScale;        // 3C
};

class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* pkData);  // slot 52

    char pad08[0x70 - 0x08];
    NiTransform m_kWorld;  // 70
};




struct hknpActivationBehavior {
    enum Enum { KEEP_DEACTIVATED, ACTIVATE, KEEP_ACTIVATION };
};

class __declspec(align(16)) hknpBody {
public:
    enum { IS_STATIC = 1, IS_DYNAMIC = 2, IS_KEYFRAMED = 4 };

    char pad00[0x40];
    hkUint32 m_flags;           // 40
    char pad44[0x68 - 0x44];
    hknpMotionId m_motionId;    // 68
    char pad6c[0x90 - 0x6c];
};



class hknpReadAccessScope {
public:
    hknpReadAccessScope(hknpThreadSafetyCheck& kCheck) : m_kCheck(kCheck) { m_kCheck.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_kCheck.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_kCheck;
};

class hknpWorld {
public:
    void predictBodyTransform(hknpBodyId bodyId, float fDeltaTime, hkTransformf& kTransformOut) const;

    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpReadAccessScope kScope(m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpReadAccessScope kScope(m_threadSafetyCheck);
        return m_motions[motionId.value()];
    }

    char pad00[0x20];
    hkArray<hknpBody> m_bodies;     // 20
    char pad30[0xe0 - 0x30];
    hkArray<hknpMotion> m_motions;  // E0
    char padf0[0x690 - 0xf0];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 690
};

class hknpBSWorld : public hknpWorld {
public:
    void markForWrite();  // write mark
    void unmarkForWrite();  // write unmark
    void unmarkForRead();  // read unmark
    void markForRead();

    void applyHardKeyFrame(hknpBodyId bodyId, const hkVector4f& kPosition, const hkQuaternionf& kOrientation,
                           float fInvDeltaTime);
    void setBodyTransform(hknpBodyId bodyId, const hkTransformf& kTransform,
                          hknpActivationBehavior::Enum eActivation);
};

// Thread-local flag: while it is set, the access scope below skips marking the world.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class hknpBSWorldAccess {
public:
    enum { READ, WRITE, NONE };

    hknpBSWorldAccess(hknpBSWorld* pWorld, int iMode) : m_pWorld(pWorld), m_iMode(iMode)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (m_pWorld) {
                if (m_iMode == READ)
                    m_pWorld->markForRead();
                else
                    m_pWorld->markForWrite();
            }
        } else {
            m_pWorld = 0;
            m_iMode = NONE;
        }
    }

    ~hknpBSWorldAccess()
    {
        if (m_pWorld) {
            if (m_iMode == READ)
                m_pWorld->unmarkForRead();
            else
                m_pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* m_pWorld;
    int m_iMode;
};

class bhkWorld {
public:
    bool IsBodyAdded(hknpBodyId bodyId) const;
};

class bhkPhysicsSystem {
public:
    hknpBodyId GetBodyId(unsigned int uiIndex) const;
    hknpBSWorld* accessWorld();
    const hknpBSWorld* getWorld() const;
    const bhkWorld* getBhkWorld() const;
};

extern __m128 vHk2BSScaleSC_bhkNPCollisionObject;  // vHk2BSScaleSC
extern __m128 vBS2HkScaleSC_bhkNPCollisionObject;  // vBS2HkScaleSC
extern const __m128 DirectX_g_XMMask3;  // keeps x, y, z
extern const __m128 DirectX_g_XMMaskW;  // keeps w
extern const __m128 DirectX_g_XMIdentityR3;  // (0, 0, 0, 1)
extern float bhkWorld_fPhysicsUpdateTimeS;
extern float bhkWorld_fPhysicsUpdateRemainderS;

class NiCollisionObject {
public:
    virtual ~NiCollisionObject();

    unsigned int m_uiRefCount;    // 08
    NiAVObject* m_pSceneObject;   // 10
};

class bhkNPCollisionObjectBase : public NiCollisionObject {
public:
    bool IsInWorld() const { return (m_usFlags >> 7) & 1; }
    bool NeedsWorldUpdate() const { return (m_usFlags >> 6) & 1; }

    unsigned short m_usFlags;  // 18

protected:
    void SetSceneGraphTransformAndNotify(const NiTransform& kTransform);
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
    virtual void UpdateWorldData(NiUpdateData&);
    bool ApplyHardKeyframe(const hkTransformf& kTransform, float fInvDeltaTime);

    NiPointer<bhkPhysicsSystem> spSystem;  // 20
    unsigned int uiSystemBodyIdx;          // 28
};

static inline void NiToHkTransform(const NiTransform& kIn, hkTransformf& kOut)
{
    kOut.getRotation().getColumn<0>().m_quad = _mm_and_ps(kIn.m_Rotate.entry[0], DirectX_g_XMMask3);
    kOut.getRotation().getColumn<1>().m_quad = _mm_and_ps(kIn.m_Rotate.entry[1], DirectX_g_XMMask3);
    kOut.getRotation().getColumn<2>().m_quad = _mm_and_ps(kIn.m_Rotate.entry[2], DirectX_g_XMMask3);
    _mm_store_si128(reinterpret_cast<__m128i*>(&kOut.getTranslation()),
                    _mm_or_si128(_mm_castps_si128(_mm_mul_ps(*reinterpret_cast<const __m128*>(&kIn.m_Translate),
                                                             vBS2HkScaleSC_bhkNPCollisionObject)),
                                 _mm_castps_si128(DirectX_g_XMIdentityR3)));
    kOut.getRotation().renormalize();
}

static inline void HkToNiTransform(const hkTransformf& kIn, NiTransform& kOut)
{
    const __m128 kMask = DirectX_g_XMMask3;
    kOut.m_Rotate.entry[0] = _mm_and_ps(kIn.getRotation().getColumn<0>().m_quad, kMask);
    kOut.m_Rotate.entry[1] = _mm_and_ps(kIn.getRotation().getColumn<1>().m_quad, kMask);
    kOut.m_Rotate.entry[2] = _mm_and_ps(kIn.getRotation().getColumn<2>().m_quad, kMask);
    __m128& kTranslate = *reinterpret_cast<__m128*>(&kOut.m_Translate);
    kTranslate = _mm_castsi128_ps(_mm_or_si128(
        _mm_castps_si128(_mm_and_ps(kTranslate, DirectX_g_XMMaskW)),
        _mm_castps_si128(_mm_mul_ps(kIn.getTranslation().m_quad, vHk2BSScaleSC_bhkNPCollisionObject))));
}

// src: PC_PDB_2019 0x141d81170
void bhkNPCollisionObject::UpdateWorldData(NiUpdateData&)
{
    NiAVObject* pkObject = m_pSceneObject;
    hknpBodyId bodyId = spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(0x7fffffff);
    if (!pkObject)
        return;

    if (!spSystem || !bodyId.isValid() || !IsInWorld()) {
        pkObject->UpdateWorldData(0);
        return;
    }

    hknpBSWorldAccess kAccess(spSystem->accessWorld(), hknpBSWorldAccess::WRITE);
    const hknpBody& kBody = spSystem->getWorld()->getBody(bodyId);
    const hknpMotion& kMotion = spSystem->getWorld()->getMotion(kBody.m_motionId);

    if (spSystem->getBhkWorld() && spSystem->getBhkWorld()->IsBodyAdded(bodyId) && !NeedsWorldUpdate()) {
        if (kBody.m_flags & hknpBody::IS_KEYFRAMED) {
            pkObject->UpdateWorldData(0);
            if (kMotion.m_firstAttachedBodyId == bodyId) {
                hkTransformf worldTransf;
                NiToHkTransform(pkObject->m_kWorld, worldTransf);
                ApplyHardKeyframe(worldTransf, bhkWorld_fPhysicsUpdateTimeS);
            }
        } else if (kBody.m_flags & hknpBody::IS_DYNAMIC) {
            const hknpBSWorld* pkWorld = spSystem->getWorld();
            float fDeltaTime = bhkWorld_fPhysicsUpdateRemainderS;
            hkTransformf bodyWorldTransf;
            spSystem->getWorld()->predictBodyTransform(bodyId, fDeltaTime, bodyWorldTransf);
            NiTransform worldTransf;
            worldTransf.m_fScale = 1.0f;
            HkToNiTransform(bodyWorldTransf, worldTransf);
            SetSceneGraphTransformAndNotify(worldTransf);
        }
    } else {
        pkObject->UpdateWorldData(0);
        if ((kBody.m_flags & hknpBody::IS_STATIC) || kMotion.m_firstAttachedBodyId == bodyId) {
            hkTransformf worldTransf;
            NiToHkTransform(m_pSceneObject->m_kWorld, worldTransf);
            if ((kBody.m_flags & hknpBody::IS_DYNAMIC) && bhkWorld_fPhysicsUpdateTimeS > 0.0f && !NeedsWorldUpdate()) {
                hkQuaternionf worldOrientation;
                worldOrientation.set(worldTransf.getRotation());
                spSystem->accessWorld()->applyHardKeyFrame(bodyId, worldTransf.getTranslation(), worldOrientation,
                                                           bhkWorld_fPhysicsUpdateTimeS);
            }
            spSystem->accessWorld()->setBodyTransform(bodyId, worldTransf, hknpActivationBehavior::ACTIVATE);
        }
        m_usFlags &= ~0x40;
    }
}
}   // namespace ns_bhkNPCollisionObject_UpdateWorldData
