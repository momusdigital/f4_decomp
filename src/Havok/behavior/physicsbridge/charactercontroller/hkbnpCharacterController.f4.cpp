// Functions of Havok/behavior/physicsbridge/charactercontroller/hkbnpCharacterController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "hknpCollisionTypes.h"

// @f4 0x141a6bd10  Havok/behavior/physicsbridge/charactercontroller/hkbnpCharacterController.cpp:196
namespace ns_hkbnpCharacterController_isInWorld {

// Holds read access to a physics world for its scope (as in the verified calcAerodynamics 0x141f957f0).
class hknpReadAccessScope
{
public:
    explicit hknpReadAccessScope(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireReadAccess(); }
    ~hknpReadAccessScope() { rCheck.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& rCheck;
};

struct hknpBodyIdBaseDiscriminant;


// One physics body (0x90 bytes); only the members used here.
struct hknpBody
{
    enum FlagsEnum
    {
        IS_STATIC = 1 << 0,
        IS_DYNAMIC = 1 << 1
    };

    hkBool32 isValid() const { return m_flags & (IS_STATIC | IS_DYNAMIC); }
    // Q14: nonzero unless the id is the invalid 0xFFFFFFFF; a != 0xFFFFFFFF compare gives cmp mem,-1 where the game
    // loads the id and increments it
    hkBool32 isAddedToWorld() const { return m_broadPhaseId + 1; }

    unsigned char    m_transform[0x40];   // 0x00 hkTransformf
    hkUint32         m_flags;             // 0x40
    unsigned char    unk44[0x28];
    hkUint32         m_broadPhaseId;      // 0x6c
    unsigned char    unk70[0x20];
};

// The physics world (layout from the 2019 PC symbols; only the members used here). isBodyValid and isBodyAdded are
// __forceinline as Havok's HK_FORCE_INLINE world accessors (src: reasoned; under /Ob1 plain inline leaves isBodyAdded a call).
class hknpWorld
{
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope readAccess(m_threadSafetyCheck);
        return bodyId.isValid() && bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }
    __forceinline hkBool32 isBodyAdded(hknpBodyId bodyId) const
    {
        hknpReadAccessScope readAccess(m_threadSafetyCheck);
        return isBodyValid(bodyId) && m_bodies[bodyId.value()].isAddedToWorld();
    }

    unsigned char                  unk000[0x20];
    hkArray<hknpBody>              m_bodies;              // 0x20 (body manager)
    unsigned char                  unk030[0x660];
    mutable hknpThreadSafetyCheck  m_threadSafetyCheck;   // 0x690
};

// src: PC_PDB_2019 (hkbCharacterController: getWorld and getBodyId are virtual slots 12 and 13)
class hkbCharacterController : public hkReferencedObject
{
public:
    virtual void applyVelocityModifiers();
    virtual void integrate();
    virtual void isIntegratedWithPhysics();
    virtual void getPosition();
    virtual void setPosition();
    virtual void getLinearVelocity();
    virtual void checkSupport();
    virtual void setCollisionFilterInfo();
    virtual hknpWorld* getWorld() const;              // 0x60
    virtual void getBodyId(hknpBodyId& bodyIdOut) const; // 0x68
};

class hkbnpPhysicsInterface;

// src: PC_PDB_2019 (hkbnpCharacterController, 80 bytes)
class hkbnpCharacterController : public hkbCharacterController
{
public:
    bool isInWorld() const;

    const hkbnpPhysicsInterface& m_physicsInterface;  // 0x10
};

// src: PC_PDB_2019 0x141a6bd10
bool hkbnpCharacterController::isInWorld() const
{
    hknpBodyId bodyId;
    getBodyId(bodyId);
    hknpWorld* world = getWorld();
    return bodyId.isValid() && world && world->isBodyAdded(bodyId);
}
}   // namespace ns_hkbnpCharacterController_isInWorld
