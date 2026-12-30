// Functions of bshavok/bhkNPCollisionObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <stdint.h>
#include <intrin.h>
#include "shared/CFilter.h"
#include "shared/HashMap.h"
#include "hknpCollisionTypes.h"
#include "NiPointer.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "NiAVObject.h"
#include "shared/NiTFlags.h"
#include "types/NiCollisionObject.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/bhkPhysicsSystem.h"

// @f4 0x141d80350  bshavok/bhkNPCollisionObject.cpp:774
namespace ns_bhkNPCollisionObject_SetTransform {
struct hknpBodyId { hknpBodyId() : value(0x7fffffff) {} uint32_t value; };
struct hknpActivationBehavior { enum Enum { KEEP_ACTIVATION = 0, ACTIVATE = 1 }; };

class hknpBSWorld
{
public:
    void setBodyTransform(hknpBodyId id, const hkTransformf& t, hknpActivationBehavior::Enum b);
};

class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int idx) const;
    hknpBSWorld* accessWorld();
    const hknpBSWorld* getWorld() const;
};

class bhkNPCollisionObject
{
public:
    char pad00[0x20];
    bhkPhysicsSystem* spSystem;   // 0x20
    unsigned int uiSystemBodyIdx; // 0x28

    bool SetTransform(const hkTransformf& arTransf);
};

// src: PC_PDB_2019 0x141d80350
bool bhkNPCollisionObject::SetTransform(const hkTransformf& arTransf)
{
    if (spSystem->getWorld())
    {
        hknpBodyId id = spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId();
        spSystem->accessWorld()->setBodyTransform(id, arTransf, hknpActivationBehavior::ACTIVATE);
        return true;
    }
    return false;
}
}   // namespace ns_bhkNPCollisionObject_SetTransform

// @f4 0x141d803e0  bshavok/bhkNPCollisionObject.cpp:938
namespace ns_bhkNPCollisionObject_GetMass {

class hknpThreadSafetyCheck
{
public:
    class ReadAccess
    {
    public:
        ReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadAccess() { m_check.releaseReadAccess(); }
        hknpThreadSafetyCheck& m_check;
    private:
        ReadAccess& operator=(const ReadAccess&);
    };

    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMass;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    uint32_t unk2C[21];

    hkSimdFloat32 getInverseMass() const
    {
        hkVector4f invInertia;
        invInertia.load<4>(m_inverseInertia);
        return invInertia.getComponent<3>();
    }

    hkSimdFloat32 getMass() const
    {
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(getInverseMass());
        return mass;
    }
};

struct hknpMotionId
{
    int m_value;
};

class hknpBody
{
public:
    uint64_t unk00[13];
    hknpMotionId m_motionId;
};

class hknpBSWorld
{
public:
    const hknpMotion& getMotion(hknpMotionId id) const
    {
        hknpThreadSafetyCheck::ReadAccess check(m_threadSafetyCheck);
        return m_motions[id.m_value];
    }

    uint64_t unk00[28];
    hknpMotion* m_motions;
    uint64_t unkE8[181];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;
    hknpBodyId GetBodyId(unsigned int index) const;
};

class bhkNPCollisionObject
{
public:
    const hknpBody* GetBody() const;
    float GetMassFromSystemData() const;
    float GetMass() const;

    const bhkPhysicsSystem* GetSystem() const { return spSystem; }

    hknpBodyId GetBodyId() const
    {
        return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(0x7fffffff);
    }

    uint64_t unk00[4];
    bhkPhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d803e0
float bhkNPCollisionObject::GetMass() const
{
    float mass = 0.0f;
    if (spSystem->getWorld())
    {
        const hknpMotion& motion = GetSystem()->getWorld()->getMotion(GetBody()->m_motionId);
        if (motion.m_firstAttachedBodyId == GetBodyId())
        {
            mass = motion.getMass().getReal();
        }
    }
    else
    {
        mass = GetMassFromSystemData();
    }
    return mass;
}
}   // namespace ns_bhkNPCollisionObject_GetMass

// @f4 0x141d804e0  bshavok/bhkNPCollisionObject.cpp:965
namespace ns_bhkNPCollisionObject_SetMass {


class hknpMotion {
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    hkHalf m_inverseInertiaAndMass[4];
};

class hknpBSWorld {
public:
    hknpMotion& accessMotion(hknpMotionId aId);
};

class bhkPhysicsSystem {
public:
    const hknpBSWorld* getWorld() const;
    hknpBSWorld* accessWorld();
};


class bhkNPCollisionObjectBase {
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
    NiPointer<bhkPhysicsSystem> spSystem;
    uint32_t uiSystemBodyIdx;

    const hknpBody* GetBody() const;
    bool SetMass(float afMass);
};

// src: PC_PDB_2019 0x141d804e0
bool bhkNPCollisionObject::SetMass(float afMass) {
    if (spSystem->getWorld()) {
        float fInvMass = afMass > 0.0f ? (1.0f / afMass) : 0.0f;
        hkSimdFloat32 invMass;
        invMass.m_real = _mm_set1_ps(fInvMass);
        hknpMotion& rMotion = spSystem->accessWorld()->accessMotion(GetBody()->m_motionId);

        hkVector4f invInertia;
        invInertia.load<4>(rMotion.m_inverseInertiaAndMass);
        hkSimdFloat32 oldInvMass = invInertia.getComponent<3>();
        hkSimdFloat32 scale;
        scale.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(oldInvMass);
        scale.mul(invMass);
        invInertia.mul(scale);
        invInertia.setComponent<3>(invMass);
        invInertia.store<4, HK_IO_NATIVE_ALIGNED, HK_ROUND_NEAREST>(rMotion.m_inverseInertiaAndMass);
        return true;
    }
    return false;
}
}   // namespace ns_bhkNPCollisionObject_SetMass

// @f4 0x141d80640  bshavok/bhkNPCollisionObject.cpp:565
namespace ns_bhkNPCollisionObject_GetCollisionFilterInfo {
// src: PC_PDB_2019 0x141d80640
// BSHavok/bhkNPCollisionObject.cpp: the filter comes from the live body when the system is in a world,
// otherwise from the system's body construction info.



// src: Havok (scoped read access on a thread safety check)
class hknpReadAccessScope
{
public:
    hknpReadAccessScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};



// src: PC_PDB_2019 (hknpBSWorld, reduced)
class hknpBSWorld
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    char m_pad[0x20];
    hkArray<hknpBody> m_bodies;                         // 0x020
    char m_pad2[0x660];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: Havok (hknpBodyCinfo, reduced)
struct hknpBodyCinfo
{
    char m_pad[0x14];
    uint32_t m_collisionFilterInfo;     // 0x14
};

// src: PC_PDB_2019 (bhkPhysicsSystem, reduced)
class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int auiIndex) const;
    const hknpBSWorld* getWorld() const;
    const hknpBodyCinfo* bhkPhysicsSystem_GetBodyCinfo(unsigned int auiIndex) const;
};


// src: PC_PDB_2019 (CFilter)
class CFilter
{
public:
    CFilter(unsigned int auiFilter) : uiFilter(auiFilter) {}

    unsigned int uiFilter;
};

// src: PC_PDB_2019 (bhkNPCollisionObject, reduced)
class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const;

    char m_pad[0x20];
    NiPointer<bhkPhysicsSystem> spSystem;   // 0x20
    unsigned int uiSystemBodyIdx;           // 0x28
};

CFilter bhkNPCollisionObject::GetCollisionFilterInfo() const
{
    hknpBodyId bodyId = spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(0x7fffffff);
    if (spSystem)
    {
        if (bodyId.isValid() && spSystem->getWorld())
        {
            return CFilter(spSystem->getWorld()->getBody(bodyId).m_collisionFilterInfo);
        }
        return CFilter(spSystem->bhkPhysicsSystem_GetBodyCinfo(uiSystemBodyIdx)->m_collisionFilterInfo);
    }
    return CFilter(0xffffffff);
}
}   // namespace ns_bhkNPCollisionObject_GetCollisionFilterInfo

// @f4 0x141d80740  bshavok/bhkNPCollisionObject.cpp:583
namespace ns_bhkNPCollisionObject_SetCollisionFilterInfo {
class bhkNPCollisionObjectBase : public NiCollisionObject {
protected:
    NiTFlags<unsigned short, bhkNPCollisionObjectBase> flags;
};

struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {
    hknpBodyId() : hkHandle(InvalidValue) {}
};

class hknpWorld {
public:
    enum RebuildCachesMode { REBUILD_COLLISION_CACHES };
};
class hknpBSWorld : public hknpWorld {
public:
    void setBodyCollisionFilterInfo(hknpBodyId bodyId, hkUint32 info, RebuildCachesMode mode);
};
class bhkPhysicsSystem {
public:
    hknpBodyId GetBodyId(unsigned int bodyIndex) const;
    const hknpBSWorld* getWorld() const;
    hknpBSWorld* accessWorld();
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
    virtual bool SetCollisionFilterInfo(CFilter filter);
    hknpBodyId GetBodyId() const
    {
        return system ? system->GetBodyId(bodyIndex) : hknpBodyId();
    }
private:
    NiPointer<bhkPhysicsSystem> system;
    unsigned int bodyIndex;
};

// src: PC_PDB_2019 0x141d80740
bool bhkNPCollisionObject::SetCollisionFilterInfo(CFilter auiFilterInfo)
{
    const hknpBodyId bodyId = GetBodyId();
    if (!bodyId.isValid() || !system->getWorld())
        return false;
    system->accessWorld()->setBodyCollisionFilterInfo(bodyId, auiFilterInfo.uiFilter, hknpWorld::REBUILD_COLLISION_CACHES);
    return true;
}
}   // namespace ns_bhkNPCollisionObject_SetCollisionFilterInfo

// @f4 0x141d80870  bshavok/bhkNPCollisionObject.cpp:871
namespace ns_bhkNPCollisionObject_IsTrigger {
struct Item
{
    char pad00[0x70];
    uint16_t index;             // 0x70
};

struct Row
{
    char pad00[0x10];
    uint8_t flag;               // 0x10
    char pad11[0x3f];
};

struct Table
{
    char pad00[0x28];
    Row* rows;        // 0x28
};

struct Context
{
    char pad00[0x5c8];
    Table* table;     // 0x5c8
    char pad5d0[0xc0];
    char lock[1];               // 0x690
};

struct Info
{
    char pad00[0x12];
    uint16_t id;                // 0x12
};

class bhkPhysicsSystem;
class bhkNPCollisionObject
{
public:
    bool bhkNPCollisionObject_IsTrigger();

    char pad00[0x20];
    bhkPhysicsSystem* source;               // 0x20
    uint32_t key;               // 0x28
};

Context* bhkPhysicsSystem_getWorld(void* source) throw();
Info* bhkPhysicsSystem_GetBodyCinfo(void* source, uint32_t key) throw();
Row* bhkPhysicsSystem_GetMaterialCinfo(void* source, uint32_t id) throw();
void hknpThreadSafetyCheck_acquireReadAccess(void* lock) throw();
void hknpThreadSafetyCheck_releaseReadAccess(void* lock) throw();
Item* bhkNPCollisionObject_GetBody(bhkNPCollisionObject* owner) throw();

struct AutoLock
{
    explicit AutoLock(void* l) throw() : lock(l) { hknpThreadSafetyCheck_acquireReadAccess(lock); }
    ~AutoLock() throw() { hknpThreadSafetyCheck_releaseReadAccess(lock); }
    void* lock;
};
bool bhkNPCollisionObject::bhkNPCollisionObject_IsTrigger()
{
    bool result;
    if (bhkPhysicsSystem_getWorld(source))
    {
        Context* context = bhkPhysicsSystem_getWorld(source);
        Table* table;
        {
            AutoLock guard(context->lock);
            table = context->table;
        }
        result = table->rows[bhkNPCollisionObject_GetBody(this)->index].flag != 0;
    }
    else
    {
        Info* info = bhkPhysicsSystem_GetBodyCinfo(source, key);
        result = bhkPhysicsSystem_GetMaterialCinfo(source, info->id)->flag != 0;
    }
    return result;
}
}   // namespace ns_bhkNPCollisionObject_IsTrigger

// @f4 0x141d80920  bshavok/bhkNPCollisionObject.cpp:884
namespace ns_bhkNPCollisionObject_IsBodyConstrainedToWorld {
struct IdEntry {
    char pad00[8];
    uint32_t id;
    uint32_t refCount;
};

struct IdEntryList;

uint32_t bhkPhysicsSystem_GetNumConstraintCinfo(IdEntryList* list);
IdEntry* bhkPhysicsSystem_GetConstraintCinfo(IdEntryList* list, uint32_t index);

struct IdEntryOwner {
    char pad00[0x20];
    IdEntryList* entries;
    uint32_t id;
};

// src: reasoned name (true when the list holds an entry with this owner's id and no references)
bool IdEntryOwner_HasFreeEntry(IdEntryOwner* owner)
{
    bool found = false;
    if (owner->entries) {
        uint32_t count = bhkPhysicsSystem_GetNumConstraintCinfo(owner->entries);
        for (uint32_t i = 0; i < count && !found; ++i) {
            IdEntry* entry = bhkPhysicsSystem_GetConstraintCinfo(owner->entries, i);
            if (entry->refCount == 0 && entry->id == owner->id) {
                found = true;
            }
        }
    }
    return found;
}
}   // namespace ns_bhkNPCollisionObject_IsBodyConstrainedToWorld

// @f4 0x141d809c0  bshavok/bhkNPCollisionObject.cpp:1146
namespace ns_bhkNPCollisionObject_IsBodyConstrained {
struct Item {
    void** obj;
};

uint32_t bhkPhysicsSystem_GetNumConstraintCinfo(void* a);
uint8_t* bhkPhysicsSystem_GetConstraintCinfo(void* a, uint32_t i);

class bhkPhysicsSystem;
struct bhkNPCollisionObject {
    uint8_t pad0[0x20];
    bhkPhysicsSystem* spSystem;
    uint32_t uiSystemBodyIdx;
    bool IsBodyConstrained();
};

struct Entry {
    void** obj;
    uint32_t a;
    uint32_t b;
};

bool bhkNPCollisionObject::IsBodyConstrained()
{
    if (spSystem)
    {
        uint32_t n = bhkPhysicsSystem_GetNumConstraintCinfo(spSystem);
        uint32_t i = 0;
        if (n != 0)
        {
            do
            {
                Entry* e = (Entry*)bhkPhysicsSystem_GetConstraintCinfo(spSystem, i);
                uint32_t k = uiSystemBodyIdx;
                if (e->a == k || e->b == k)
                {
                    typedef int (*Fn)(void*);
                    void** vt = (void**)*e->obj;
                    if (((Fn)vt[4])(e->obj) != 11)
                        return true;
                }
                i++;
            } while (i < n);
        }
    }
    return false;
}
}   // namespace ns_bhkNPCollisionObject_IsBodyConstrained

// @f4 0x141d80a50  bshavok/bhkNPCollisionObject.cpp:1130
namespace ns_bhkNPCollisionObject_IsBodyConstrainedChild {
// The container that is scanned.  src: reasoned name
struct EntryContainer;

// One entry of the container; the value compared below sits at +0x08.
// src: reasoned name
struct ContainerEntry {
    char pad00[8];
    uint32_t value;  // +0x08
};

// The object holding the container and the value it looks for.  src: reasoned name
struct EntryHolder {
    char pad00[0x20];
    EntryContainer* container;  // +0x20
    uint32_t wanted;            // +0x28
};

extern "C" uint32_t bhkPhysicsSystem_GetNumConstraintCinfo(EntryContainer* container);
extern "C" ContainerEntry* bhkPhysicsSystem_GetConstraintCinfo(EntryContainer* container, uint32_t index);

// Tells whether the container holds an entry whose value matches the holder's.
// src: reasoned name
bool HasWantedEntry(EntryHolder* self)
{
    bool found = false;

    if (self->container != NULL) {
        uint32_t count = bhkPhysicsSystem_GetNumConstraintCinfo(self->container);

        for (uint32_t index = 0; index < count && !found; ++index) {
            ContainerEntry* entry = bhkPhysicsSystem_GetConstraintCinfo(self->container, index);
            if (entry->value == self->wanted)
                found = true;
        }
    }

    return found;
}
}   // namespace ns_bhkNPCollisionObject_IsBodyConstrainedChild

// @f4 0x141d80ae0  bshavok/bhkNPCollisionObject.cpp:901
namespace ns_bhkNPCollisionObject_IsCompoundBody {
class hknpBSWorld;

struct hknpBodyId
{
    int m_serialAndIndex;
};

class hknpBody
{
public:
    unsigned char pad00[0x60];
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
};

struct hknpBodyCinfo
{
    unsigned char pad00[0xc];
    hknpMotionId m_motionId;
};


const hknpBodyCinfo* bhkPhysicsSystem_GetBodyCinfo(const bhkPhysicsSystem* apSystem, unsigned int auiIndex);
unsigned int bhkPhysicsSystem_GetNumBodies(const bhkPhysicsSystem* apSystem);

class bhkNPCollisionObject
{
public:
    unsigned char pad00[0x20];
    bhkPhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;

    const hknpBody* GetBody() const;
    bool IsCompoundBody() const;
};

// src: PC_PDB_2019 0x141d80ae0
bool bhkNPCollisionObject::IsCompoundBody() const
{
    bool bResult = false;
    if (spSystem)
    {
        if (spSystem->getWorld() && GetBody())
        {
            const hknpBody* pBody = GetBody();
            bResult = pBody->m_nextAttachedBodyId.m_serialAndIndex != pBody->m_id.m_serialAndIndex
                && pBody->m_nextAttachedBodyId.m_serialAndIndex != 0x7fffffff;
        }
        else
        {
            hknpMotionId motionId = bhkPhysicsSystem_GetBodyCinfo(spSystem, uiSystemBodyIdx)->m_motionId;
            if (motionId.isValid())
            {
                unsigned int uiCount = bhkPhysicsSystem_GetNumBodies(spSystem);
                for (unsigned int i = 0; i < uiCount && !bResult; ++i)
                {
                    if (i != uiSystemBodyIdx)
                        bResult = bhkPhysicsSystem_GetBodyCinfo(spSystem, i)->m_motionId == motionId;
                }
            }
        }
    }
    return bResult;
}
}   // namespace ns_bhkNPCollisionObject_IsCompoundBody

// @f4 0x141d80bf0  bshavok/bhkNPCollisionObject.cpp:929
namespace ns_bhkNPCollisionObject_IsBodyFirstAttachedToMotion {
struct hknpBodyId
{
    hknpBodyId() : m_serialAndIndex(0x7fffffff) {}
    explicit hknpBodyId(uint32_t aVal) : m_serialAndIndex(aVal) {}

    bool operator==(const hknpBodyId& aOther) const
    {
        return m_serialAndIndex == aOther.m_serialAndIndex;
    }

    uint32_t m_serialAndIndex;
};


struct hknpReadAccess
{
    hknpReadAccess(hknpThreadSafetyCheck& aCheck) : m_check(aCheck)
    {
        m_check.acquireReadAccess();
    }
    ~hknpReadAccess()
    {
        m_check.releaseReadAccess();
    }
    hknpThreadSafetyCheck& m_check;
};

class hknpMotion
{
public:
    uint8_t pad00[0x28];
    hknpBodyId m_firstAttachedBodyId;
    uint8_t pad2C[0x54];
};

struct hknpMotionId
{
    int32_t m_value;
};

class hknpBody
{
public:
    uint8_t pad00[0x68];
    hknpMotionId m_motionId;
};

class hknpBSWorld
{
public:
    uint8_t pad00[0xe0];
    hknpMotion* m_motions;
    uint8_t padE8[0x5a8];
    mutable hknpThreadSafetyCheck m_safetyCheck;
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;
    hknpBodyId GetBodyId(uint32_t auiBodyIdx) const;
};

class bhkNPCollisionObjectBase
{
public:
    uint8_t pad00[0x20];
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    const hknpBody* GetBody() const;

    hknpBodyId GetBodyId() const
    {
        return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId();
    }

    bool IsBodyFirstAttachedToMotion() const;

    bhkPhysicsSystem* spSystem;
    uint32_t uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d80bf0
bool bhkNPCollisionObject::IsBodyFirstAttachedToMotion() const
{
    bool bResult = false;
    if (spSystem && spSystem->getWorld() && GetBody())
    {
        hknpBodyId bodyId = GetBodyId();
        const bhkPhysicsSystem* pSystem = spSystem;
        hknpMotionId motionId = GetBody()->m_motionId;
        const hknpBSWorld* pWorld = pSystem->getWorld();
        const hknpMotion* pMotion;
        {
            hknpReadAccess guard(pWorld->m_safetyCheck);
            pMotion = &pWorld->m_motions[motionId.m_value];
        }
        bResult = (pMotion->m_firstAttachedBodyId == bodyId);
    }
    return bResult;
}
}   // namespace ns_bhkNPCollisionObject_IsBodyFirstAttachedToMotion

// @f4 0x141d80cd0  bshavok/bhkNPCollisionObject.cpp:1017
namespace ns_bhkNPCollisionObject_IsBodyStaticOrKeyframed {
struct Block64
{
    unsigned long long q0, q1, q2, q3, q4, q5, q6, q7;
};

struct hknpBodyId
{
    hknpBodyId() : m_serialAndIndex(0x7fffffff) {}
    int m_serialAndIndex;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBody
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
};

class hknpWorld
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    hknpBody* m_bodies;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    Block64 blk040;
    Block64 blk080;
    Block64 blk0c0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    Block64 blk1c0;
    Block64 blk200;
    Block64 blk240;
    Block64 blk280;
    Block64 blk2c0;
    Block64 blk300;
    Block64 blk340;
    Block64 blk380;
    Block64 blk3c0;
    Block64 blk400;
    Block64 blk440;
    Block64 blk480;
    Block64 blk4c0;
    Block64 blk500;
    Block64 blk540;
    Block64 blk580;
    Block64 blk5c0;
    Block64 blk600;
    Block64 blk640;
    unsigned long long unk680;
    unsigned long long unk688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadGuard
    {
        hknpThreadSafetyCheck* check;
        ReadGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
        ~ReadGuard() { check->releaseReadAccess(); }
    };

    const hknpBody& getBody(hknpBodyId aBodyId) const
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_bodies[aBodyId.m_serialAndIndex];
    }
};

class hknpBSWorld : public hknpWorld
{
};

class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int auiIdx) const;
    const hknpBSWorld* getWorld() const;
};

class bhkNPCollisionObject
{
public:
    bool IsBodyStaticOrKeyframed() const;

    hknpBodyId GetBodyId() const
    {
        return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId();
    }

    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    bhkPhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d80cd0
bool bhkNPCollisionObject::IsBodyStaticOrKeyframed() const
{
    bool bResult = true;
    if (spSystem->getWorld())
    {
        hknpBodyId bodyId = GetBodyId();
        const hknpBody& body = spSystem->getWorld()->getBody(bodyId);
        bResult = (body.m_flags & 5) != 0;
    }
    return bResult;
}
}   // namespace ns_bhkNPCollisionObject_IsBodyStaticOrKeyframed

// @f4 0x141d80d70  bshavok/bhkNPCollisionObject.cpp:1027
namespace ns_bhkNPCollisionObject_IsBodyStatic {

// scoped read access on the world's thread-safety check
struct ReadAccessScope
{
    explicit ReadAccessScope(hknpThreadSafetyCheck& arCheck) throw() : check(arCheck) { check.acquireReadAccess(); }
    ~ReadAccessScope() throw() { check.releaseReadAccess(); }
    hknpThreadSafetyCheck& check;
};

struct hknpBodyId
{
    hknpBodyId() {}
    explicit hknpBodyId(unsigned int auiSerialAndIndex) : m_serialAndIndex(auiSerialAndIndex) {}
    hknpBodyId(const hknpBodyId& other) : m_serialAndIndex(other.m_serialAndIndex) {}
    int value() const { return (int)m_serialAndIndex; }
    unsigned int m_serialAndIndex;
};

struct hknpBody
{
    bool isStatic() const { return m_flags & 1 ? true : false; }

    char pad00[0x40];
    unsigned int m_flags;               // 0x40
    char pad44[0x4c];
};

class hknpBSWorld
{
public:
    const hknpBody& getBody(hknpBodyId id) const
    {
        ReadAccessScope scope(m_threadSafetyCheck);
        return m_bodies[id.value()];
    }

    char pad00[0x20];
    hknpBody* m_bodies;                         // 0x20
    char pad28[0x690 - 0x28];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;
    hknpBodyId GetBodyId(unsigned int auiIndex) const;
};


class bhkNPCollisionObject
{
public:
    bool IsBodyStatic() const;

    char pad00[0x20];
    NiPointer<bhkPhysicsSystem> spSystem;   // 0x20
    unsigned int uiSystemBodyIdx;           // 0x28
};

// src: PC_PDB_2019 0x141d80d70
bool bhkNPCollisionObject::IsBodyStatic() const
{
    if (spSystem->getWorld())
    {
        hknpBodyId id = spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(0x7fffffff);
        return spSystem->getWorld()->getBody(id).isStatic();
    }
    return true;
}
}   // namespace ns_bhkNPCollisionObject_IsBodyStatic

// @f4 0x141d80e10  bshavok/bhkNPCollisionObject.cpp:1037
namespace ns_bhkNPCollisionObject_IsBodyKeyframed {
struct Block64
{
    unsigned long long q0, q1, q2, q3, q4, q5, q6, q7;
};

struct hknpBodyId
{
    hknpBodyId() : m_serialAndIndex(0x7fffffff) {}
    int m_serialAndIndex;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBody
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
};

class hknpWorld
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    hknpBody* m_bodies;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    Block64 blk040;
    Block64 blk080;
    Block64 blk0c0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    Block64 blk1c0;
    Block64 blk200;
    Block64 blk240;
    Block64 blk280;
    Block64 blk2c0;
    Block64 blk300;
    Block64 blk340;
    Block64 blk380;
    Block64 blk3c0;
    Block64 blk400;
    Block64 blk440;
    Block64 blk480;
    Block64 blk4c0;
    Block64 blk500;
    Block64 blk540;
    Block64 blk580;
    Block64 blk5c0;
    Block64 blk600;
    Block64 blk640;
    unsigned long long unk680;
    unsigned long long unk688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadGuard
    {
        hknpThreadSafetyCheck* check;
        ReadGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
        ~ReadGuard() { check->releaseReadAccess(); }
    };

    const hknpBody& getBody(hknpBodyId aBodyId) const
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_bodies[aBodyId.m_serialAndIndex];
    }
};

class hknpBSWorld : public hknpWorld
{
};

class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int auiIdx) const;
    const hknpBSWorld* getWorld() const;
};

class bhkNPCollisionObject
{
public:
    bool IsBodyKeyframed() const;

    hknpBodyId GetBodyId() const
    {
        return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId();
    }

    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    bhkPhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d80e10
bool bhkNPCollisionObject::IsBodyKeyframed() const
{
    bool bResult = true;
    if (spSystem->getWorld())
    {
        hknpBodyId bodyId = GetBodyId();
        const hknpBody& body = spSystem->getWorld()->getBody(bodyId);
        bResult = (body.m_flags & 4) != 0;
    }
    return bResult;
}
}   // namespace ns_bhkNPCollisionObject_IsBodyKeyframed

// @f4 0x141d80eb0  bshavok/bhkNPCollisionObject.cpp:1048
namespace ns_bhkNPCollisionObject_IsActive {

// scoped read access on the world's thread-safety check
struct ReadAccessScope
{
    explicit ReadAccessScope(hknpThreadSafetyCheck& arCheck) throw() : check(arCheck) { check.acquireReadAccess(); }
    ~ReadAccessScope() throw() { check.releaseReadAccess(); }
    hknpThreadSafetyCheck& check;
};

struct hknpBodyId
{
    hknpBodyId() {}
    explicit hknpBodyId(unsigned int auiSerialAndIndex) : m_serialAndIndex(auiSerialAndIndex) {}
    hknpBodyId(const hknpBodyId& other) : m_serialAndIndex(other.m_serialAndIndex) {}
    int value() const { return (int)m_serialAndIndex; }
    unsigned int m_serialAndIndex;
};

struct hknpBody
{
    bool isActive() const { return (m_flags >> 3) & 1; }

    char pad00[0x40];
    unsigned int m_flags;               // 0x40
    char pad44[0x4c];
};

class hknpBSWorld
{
public:
    const hknpBody& getBody(hknpBodyId id) const
    {
        ReadAccessScope scope(m_threadSafetyCheck);
        return m_bodies[id.value()];
    }

    char pad00[0x20];
    hknpBody* m_bodies;                         // 0x20
    char pad28[0x690 - 0x28];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;
    hknpBodyId GetBodyId(unsigned int auiIndex) const;
};


class bhkNPCollisionObject
{
public:
    bool IsActive() const;

    char pad00[0x20];
    NiPointer<bhkPhysicsSystem> spSystem;   // 0x20
    unsigned int uiSystemBodyIdx;           // 0x28
};

// src: PC_PDB_2019 0x141d80eb0
bool bhkNPCollisionObject::IsActive() const
{
    bool bActive = false;
    if (spSystem->getWorld())
    {
        hknpBodyId id = spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(0x7fffffff);
        bActive = spSystem->getWorld()->getBody(id).isActive();
    }
    return bActive;
}
}   // namespace ns_bhkNPCollisionObject_IsActive

// @f4 0x141d80f50  bshavok/bhkNPCollisionObject.cpp:1058
namespace ns_bhkNPCollisionObject_IsAddedToWorld {
struct Block64
{
    unsigned long long q0, q1, q2, q3, q4, q5, q6, q7;
};

struct hknpBodyId
{
    hknpBodyId() : m_serialAndIndex(0x7fffffff) {}
    int m_serialAndIndex;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};


class hknpWorld
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    hknpBody* m_bodies;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    Block64 blk040;
    Block64 blk080;
    Block64 blk0c0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    Block64 blk1c0;
    Block64 blk200;
    Block64 blk240;
    Block64 blk280;
    Block64 blk2c0;
    Block64 blk300;
    Block64 blk340;
    Block64 blk380;
    Block64 blk3c0;
    Block64 blk400;
    Block64 blk440;
    Block64 blk480;
    Block64 blk4c0;
    Block64 blk500;
    Block64 blk540;
    Block64 blk580;
    Block64 blk5c0;
    Block64 blk600;
    Block64 blk640;
    unsigned long long unk680;
    unsigned long long unk688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadGuard
    {
        hknpThreadSafetyCheck* check;
        ReadGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
        ~ReadGuard() { check->releaseReadAccess(); }
    };

    const hknpBody& getBody(hknpBodyId aBodyId) const
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_bodies[aBodyId.m_serialAndIndex];
    }
};

class hknpBSWorld : public hknpWorld
{
};

class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int auiIdx) const;
    const hknpBSWorld* getWorld() const;
};

class bhkNPCollisionObject
{
public:
    bool IsAddedToWorld() const;

    hknpBodyId GetBodyId() const
    {
        return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId();
    }

    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    bhkPhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d80f50
bool bhkNPCollisionObject::IsAddedToWorld() const
{
    bool bResult = false;
    if (spSystem->getWorld())
    {
        hknpBodyId bodyId = GetBodyId();
        const hknpBody& body = spSystem->getWorld()->getBody(bodyId);
        bResult = (body.m_broadPhaseId + 1 != 0);
    }
    return bResult;
}
}   // namespace ns_bhkNPCollisionObject_IsAddedToWorld

// @f4 0x141d80ff0  bshavok/bhkNPCollisionObject.cpp:1069
namespace ns_bhkNPCollisionObject_IsPendingAddToWorld {
struct Block64
{
    unsigned long long q0, q1, q2, q3, q4, q5, q6, q7;
};

struct hknpBodyId
{
    hknpBodyId() : m_serialAndIndex(0x7fffffff) {}
    int m_serialAndIndex;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBody
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
};

class hknpWorld
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    hknpBody* m_bodies;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    Block64 blk040;
    Block64 blk080;
    Block64 blk0c0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    Block64 blk1c0;
    Block64 blk200;
    Block64 blk240;
    Block64 blk280;
    Block64 blk2c0;
    Block64 blk300;
    Block64 blk340;
    Block64 blk380;
    Block64 blk3c0;
    Block64 blk400;
    Block64 blk440;
    Block64 blk480;
    Block64 blk4c0;
    Block64 blk500;
    Block64 blk540;
    Block64 blk580;
    Block64 blk5c0;
    Block64 blk600;
    Block64 blk640;
    unsigned long long unk680;
    unsigned long long unk688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadGuard
    {
        hknpThreadSafetyCheck* check;
        ReadGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
        ~ReadGuard() { check->releaseReadAccess(); }
    };

    const hknpBody& getBody(hknpBodyId aBodyId) const
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_bodies[aBodyId.m_serialAndIndex];
    }
};

class hknpBSWorld : public hknpWorld
{
};

class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int auiIdx) const;
    const hknpBSWorld* getWorld() const;
};

class bhkNPCollisionObject
{
public:
    bool IsPendingAddToWorld() const;

    hknpBodyId GetBodyId() const
    {
        return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId();
    }

    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    bhkPhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d80ff0
bool bhkNPCollisionObject::IsPendingAddToWorld() const
{
    if (spSystem && spSystem->getWorld())
    {
        hknpBodyId bodyId = GetBodyId();
        const hknpBody& body = spSystem->getWorld()->getBody(bodyId);
        if ((body.m_flags & 0x40000) != 0)
            return true;
    }
    return false;
}
}   // namespace ns_bhkNPCollisionObject_IsPendingAddToWorld

// @f4 0x141d83040  gamebryo/corelibs/nimain/NiCollisionObject.h:74
class bhkNPCollisionObjectBase;

void NiCollisionObject_Convert(bhkNPCollisionObjectBase*)
{
}

// @f4 0x141d83050  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_bhkNPCollisionObjectUnlinked(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x141d830e0  bscore/BSTScatterTable.h:236
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_bhkNPCollisionObjectUnlinked(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}

// @f4 0x141d83130  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_bhkNPCollisionObjectUnlinked {
// BSTScatterTableKernel_GetOccupied_bhkNPCollisionObjectUnlinked: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_bhkNPCollisionObjectUnlinked(Entry* apStart, Entry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_bhkNPCollisionObjectUnlinked

// @f4 0x141d83150  bshavok/bhkNPCollisionObject.h:122
class NiRTTI;
class bhkNPCollisionObject;
extern const NiRTTI bhkNPCollisionObject_ms_RTTI;

// src: RTTI identifies the receiver of bhkNPCollisionObject_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* bhkNPCollisionObject_GetRTTI(const bhkNPCollisionObject*)
{
    return &bhkNPCollisionObject_ms_RTTI;
}

// @f4 0x141d83160  bshavok/bhkNPCollisionObject.h:47
class NiRTTI;
class bhkNPCollisionObjectBase;
extern const NiRTTI bhkNPCollisionObjectBase_ms_RTTI;

// src: RTTI identifies the receiver of bhkNPCollisionObjectBase_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* bhkNPCollisionObjectBase_GetRTTI(const bhkNPCollisionObjectBase*)
{
    return &bhkNPCollisionObjectBase_ms_RTTI;
}

// @f4 0x141d83170  bshavok/bhkNPCollisionObject.h:352
namespace ns_bhkNPCollisionObjectUnlinked_GetRTTI {
class NiRTTI;
extern char bhkNPCollisionObjectUnlinked_ms_RTTI;

class BGSProcedureRangeExecState
{
public:
    const void* bhkNPCollisionObjectUnlinked_GetRTTI() const;
};

const void* BGSProcedureRangeExecState::bhkNPCollisionObjectUnlinked_GetRTTI() const
{
    return &bhkNPCollisionObjectUnlinked_ms_RTTI;
}
}   // namespace ns_bhkNPCollisionObjectUnlinked_GetRTTI

// @f4 0x141d83180  bshavok/bhkNPCollisionObject.h:375
class NiRTTI;
class bhkNPCollisionProxyObject;
extern const NiRTTI bhkNPCollisionProxyObject_ms_RTTI;

// src: RTTI identifies the receiver of bhkNPCollisionProxyObject_GetRTTI_bhkNPCollisionObject. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* bhkNPCollisionProxyObject_GetRTTI(const bhkNPCollisionProxyObject*)
{
    return &bhkNPCollisionProxyObject_ms_RTTI;
}

// @f4 0x141d83190  bscore/BSTScatterTable.h:1634
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash_NiPointer(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, 0);
    return hash;
}

// @f4 0x141d831e0  gamebryo/corelibs/nimain/NiCollisionObject.h:70
class bhkNPCollisionObjectBase;

void NiCollisionObject_Initialize(bhkNPCollisionObjectBase*)
{
}

// @f4 0x141d831f0  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_bhkNPCollisionObjectUnlinked {
// Stand-in for the owner object; only the entry count is named.
struct EntryCountOwner {
    uint32_t field_0;
    uint32_t count;
};

// One 16-byte entry of the holder's array; only the key is written here.
struct KeyedEntry {
    uint64_t key;
    uint64_t value;
};

// Stand-in for the holder: its entry array starts at offset 8.
struct EntryHolder {
    uint64_t field_0;
    KeyedEntry first;
};
// Clears the key of each of the owner's count entries in the holder's array.
void BSTScatterTableKernel_InitializeTable_NiPointer(EntryCountOwner* owner, EntryHolder* apTable) {
    if (apTable != 0) {
        uint32_t count = owner->count;
        if (count != 0) {
            for (KeyedEntry* entry = &apTable->first; count != 0; ++entry) {
                entry->key = 0;
                --count;
            }
        }
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_bhkNPCollisionObjectUnlinked

// @f4 0x141d83210  bshavok/bhkNPCollisionObject.h:89
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
};


void bhkNPCollisionObjectBase_LockMotion(Object* apArg1)
{
    apArg1->vf44();
}

// @f4 0x141d83220  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_bhkNPCollisionObjectUnlinked()
{
}

// @f4 0x141d83230  bshavok/bhkNPCollisionObject.h:97
extern "C" {
    extern void* bhkNPCollisionObjectBase_pTransChangeFunc;
}

extern "C" void bhkNPCollisionObjectBase_NotifyTransChange()
{
    void* func_ptr = bhkNPCollisionObjectBase_pTransChangeFunc;

    if (func_ptr != nullptr)
    {
        void (*target_func)() = (void (*)())func_ptr;
        target_func();
    }
}

// @f4 0x141d83250  bscore/BSTScatterTable.h:77
// Returns its argument unchanged.
void* BSTScatterTableEntry_QKey_bhkNPCollisionObjectUnlinked(void* object)
{
    return object;
}

// @f4 0x141d83260  bscore/bstset.h:32
void* BSTSetKeyValuePolicy_QKey_bhkNPCollisionObjectUnlinked(void* value)
{
    return value;
}

// @f4 0x141d83270  bscore/bstset.h:91
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTSetBase_QSize_NiPointer(Obj* self) { return self->m_a - self->m_b; }

// @f4 0x141d83280  bscore/BSTScatterTable.h:1243
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_bhkNPCollisionObjectUnlinked(const Record* record)
{
    return record->unk04 - record->unk08;
}

// @f4 0x141d83290  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_bhkNPCollisionObjectUnlinked {
extern char BSTScatterTableKernel_deadbeef_bhkNPCollisionObjectUnlinked;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_bhkNPCollisionObjectUnlinked() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_bhkNPCollisionObjectUnlinked() const
{
    return &BSTScatterTableKernel_deadbeef_bhkNPCollisionObjectUnlinked;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_bhkNPCollisionObjectUnlinked

// @f4 0x141d832a0  bscore/BSTScatterTable.h:78
void* BSTScatterTableEntry_QValue_bhkNPCollisionObjectUnlinked(void* value)
{
    return value;
}

// @f4 0x141d832b0  bscore/bstset.h:33
void* BSTSetKeyValuePolicy_QValue_bhkNPCollisionObjectUnlinked(void* value)
{
    return value;
}

// @f4 0x141d832c0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_bhkNPCollisionObjectUnlinked {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_bhkNPCollisionObjectUnlinked
{
    unsigned __int64 key;
    Entry_BSTScatterTableBase_Rehash_bhkNPCollisionObjectUnlinked* next;
};

struct Table_BSTScatterTableBase_Rehash_bhkNPCollisionObjectUnlinked
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_bhkNPCollisionObjectUnlinked* entries;
};

void BSTScatterTableKernel_SetAt_bhkNPCollisionObject_2(Table_BSTScatterTableBase_Rehash_bhkNPCollisionObjectUnlinked* table, Entry_BSTScatterTableBase_Rehash_bhkNPCollisionObjectUnlinked* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_bhkNPCollisionObjectUnlinked* source);

void BSTScatterTableBase_Rehash_bhkNPCollisionObjectUnlinked(Table_BSTScatterTableBase_Rehash_bhkNPCollisionObjectUnlinked* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_bhkNPCollisionObjectUnlinked* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_bhkNPCollisionObjectUnlinked* entries = (Entry_BSTScatterTableBase_Rehash_bhkNPCollisionObjectUnlinked*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_bhkNPCollisionObjectUnlinked), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_bhkNPCollisionObjectUnlinked* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_bhkNPCollisionObject_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_bhkNPCollisionObjectUnlinked

// @f4 0x141d833f0  bscore/BSTScatterTable.h:691
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_bhkNPCollisionObjectUnlinked(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_bhkNPCollisionObjectUnlinked(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_bhkNPCollisionObjectUnlinked(self, a, b, c, scratch);
}

// @f4 0x141d83410  bscore/bstset.h:84
namespace ns_BSTSetBase_RemoveElement_NiPointer {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_bhkNPCollisionObjectUnlinked(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTSetBase_RemoveElement_NiPointer(UnkOwner* owner, uint64_t* arElem)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *arElem, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_bhkNPCollisionObjectUnlinked(table, table->unk20, hash, arElem, &result);
}
}   // namespace ns_BSTSetBase_RemoveElement_NiPointer

// @f4 0x141d83460  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_bhkNPCollisionObjectUnlinked {
void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t data, uint32_t seed);    // CRC32 of a 64-bit value

inline uint32_t CalculateCRC(uint64_t data)
{
    uint32_t crc;
    BSCRC32_GenerateCRC_uint64(crc, data, 0);
    return crc;
}

struct Entry;

class ScatterTable
{
public:
    void BSTScatterTableBase_RemoveImpl_bhkNPCollisionObjectUnlinked(const uint64_t* key);
    void BSTScatterTableKernel_ConditionalRemoveAt_bhkNPCollisionObjectUnlinked(Entry* entries, uint32_t hash, const uint64_t* key, bool* removed);

    char pad00[0x20];
    Entry* entries;   // 0x20
};

// Looks the key up (removing it) via BSTScatterTableKernel_ConditionalRemoveAt_bhkNPCollisionObjectUnlinked.
void ScatterTable::BSTScatterTableBase_RemoveImpl_bhkNPCollisionObjectUnlinked(const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(hash, *aKey, 0);
    bool removed;
    BSTScatterTableKernel_ConditionalRemoveAt_bhkNPCollisionObjectUnlinked(entries, hash, aKey, &removed);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_bhkNPCollisionObjectUnlinked

// @f4 0x141d834b0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_bhkNPCollisionObject_2 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_bhkNPCollisionObject_2(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_bhkNPCollisionObject_2

// @f4 0x141d83650  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_bhkNPCollisionObject(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_bhkNPCollisionObjectUnlinked(HashMap* map);

void BSTScatterTableBase_SetAtImpl_bhkNPCollisionObject_2(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_bhkNPCollisionObject(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_bhkNPCollisionObjectUnlinked(map);
}
