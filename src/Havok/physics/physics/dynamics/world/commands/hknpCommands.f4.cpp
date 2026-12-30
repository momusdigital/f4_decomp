// Functions of Havok/physics/physics/dynamics/world/commands/hknpCommands in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "types/hkCommand.h"
#include "types/hkSecondaryCommandDispatcher.h"

// @f4 0x14176f830  Havok/physics/physics/dynamics/world/commands/hknpCommands.cpp:15
namespace ns_hknpApiCommandProcessor_exec {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;

class hknpShape;





struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
    int value() const { return (int)m_serialAndIndex; }
};
struct hknpMotionId
{
    hkUint32 m_serialAndIndex;
};
struct hknpMaterialId
{
    hkUint16 m_value;
    int value() const { return m_value; }
};
struct hknpMotionPropertiesId
{
    hkUint16 m_value;
};
struct hknpCollisionFlags
{
    hkUint32 m_storage;
};

struct hknpActivationMode
{
    enum Enum { ACTIVATE = 1 };
};
struct hknpActivationBehavior
{
    enum Enum { KEEP_DEACTIVATED, ACTIVATE };
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    char m_data[8];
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

class hknpBody
{
public:
    bool isValid() const { return m_broadPhaseId + 1 != 0; }

    char m_pad0[0x6c];
    hkUint32 m_broadPhaseId;
    char m_pad70[0x20];
};

class hknpMaterial
{
public:
    hknpMaterial(const hknpMaterial& other);

    hkStringPtr m_name;
    char m_pad08[0xa];
    hkUint16 m_triggerManifoldTolerance;
    char m_pad14[2];
    hkUint16 m_softContactSeperationVelocity;
    char m_pad18[0x38];
};

class hknpMaterialLibrary
{
public:
    void updateEntry(hknpMaterialId materialId, const hknpMaterial& material);
    const hknpMaterial& getEntry(hknpMaterialId materialId) const { return m_entries[materialId.value()]; }

    char m_pad0[0x28];
    hknpMaterial* m_entries;
};

class hknpDeactivationManager
{
public:
    void forceIslandOfBodyToDeactivate(hknpBodyId bodyId);
};

class hknpWorld
{
public:
    enum AdditionMode {};
    enum AdditionFlagsEnum {};
    enum UpdateMassPropertiesMode { REBUILD_MASS_PROPERTIES = 1 };
    enum RebuildCachesMode { REBUILD_COLLISION_CACHES };
    enum PivotLocation {};
    typedef hkFlags<AdditionFlagsEnum, hkUint8> AdditionFlags;

    void addBodies(const hknpBodyId* ids, int numIds, AdditionMode mode, AdditionFlags flags);
    void destroyBodies(const hknpBodyId* ids, int numIds, hknpActivationMode::Enum activationMode);
    void removeBodies(const hknpBodyId* ids, int numIds, hknpActivationMode::Enum activationMode);
    void attachBodies(hknpBodyId compoundBodyId, const hknpBodyId* ids, int numIds, UpdateMassPropertiesMode mode);
    void detachBodies(const hknpBodyId* ids, int numIds, UpdateMassPropertiesMode mode);
    void setBodyTransform(hknpBodyId bodyId, const hkTransformf& transform, hknpActivationBehavior::Enum activation);
    void setBodyPosition(hknpBodyId bodyId, const hkVector4f& position, hknpActivationBehavior::Enum activation);
    void setBodyOrientation(hknpBodyId bodyId, const hkQuaternionf& orientation, PivotLocation pivot,
                            hknpActivationBehavior::Enum activation);
    void setBodyVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity, const hkVector4f& angularVelocity);
    void setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity);
    void setBodyAngularVelocity(hknpBodyId bodyId, const hkVector4f& angularVelocity);
    void applyBodyLinearImpulse(hknpBodyId bodyId, const hkVector4f& impulse);
    void applyBodyAngularImpulse(hknpBodyId bodyId, const hkVector4f& impulse);
    void applyBodyImpulseAt(hknpBodyId bodyId, const hkVector4f& impulse, const hkVector4f& position);
    void setBodyVelocityAt(hknpBodyId bodyId, const hkVector4f& velocity, const hkVector4f& position);
    void reintegrateBody(hknpBodyId bodyId, float t);
    void setBodyMotion(hknpBodyId bodyId, hknpMotionId motionId, RebuildCachesMode cacheBehavior);
    void setBodyMass(hknpBodyId bodyId, float mass);
    void setBodyCenterOfMass(hknpBodyId bodyId, const hkVector4f& centerOfMass);
    void setBodyShape(hknpBodyId bodyId, const hknpShape* shape);
    void setBodyMotionProperties(hknpBodyId bodyId, hknpMotionPropertiesId motionPropertiesId);
    void setBodyMaterial(hknpBodyId bodyId, hknpMaterialId materialId, RebuildCachesMode cacheBehavior);
    void setBodyQuality(hknpBodyId bodyId, hknpBodyQualityId qualityId, RebuildCachesMode cacheBehavior);
    void activateBody(hknpBodyId bodyId);
    void setBodyCollisionFilterInfo(hknpBodyId bodyId, hkUint32 collisionFilterInfo, RebuildCachesMode cacheBehavior);
    void enableBodyFlags(hknpBodyId bodyId, hknpCollisionFlags flags, RebuildCachesMode cacheBehavior);
    void disableBodyFlags(hknpBodyId bodyId, hknpCollisionFlags flags, RebuildCachesMode cacheBehavior);
    void rebuildBodyCollisionCaches(hknpBodyId bodyId);
    void updateBodyCollisionCaches(hknpBodyId bodyId);
    void setBodyDeactivationEnabled(hknpBodyId bodyId, bool enabled);
    void setBodyCollisionLookAheadDistance(hknpBodyId bodyId, float distance, const hkVector4f& tempExpansionVelocity);
    void setGravity(const hkVector4f& gravity);

    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpReadScope rs(m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }
    __forceinline const hknpMaterialLibrary* getMaterialLibrary() const
    {
        hknpReadScope rs(m_threadSafetyCheck);
        return m_materialLibrary;
    }
    __forceinline hknpMaterialLibrary* accessMaterialLibrary()
    {
        hknpWriteScope ws(m_threadSafetyCheck);
        { hknpReadScope rs(m_threadSafetyCheck); }
        return m_materialLibrary;
    }

    char m_pad0[0x20];
    hknpBody* m_bodies;
    char m_pad28[0x478];
    hknpDeactivationManager* m_deactivationManager;
    char m_pad4a8[0x120];
    hknpMaterialLibrary* m_materialLibrary;
    char m_pad5d0[0xc0];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};


struct hknpApiCommand : public hkCommand
{
    hknpBodyId m_bodyId;
};

struct hknpAddBodyCommand : public hknpApiCommand
{
    hknpWorld::AdditionMode m_additionMode;
    hknpWorld::AdditionFlags m_additionFlags;
};
struct hknpAttachBodyCommand : public hknpApiCommand
{
    hknpBodyId m_compoundBodyId;
    hknpWorld::UpdateMassPropertiesMode m_updateMassProperties;
};
struct hknpDetachBodyCommand : public hknpApiCommand
{
    hknpWorld::UpdateMassPropertiesMode m_updateMassProperties;
};
struct hknpSetBodyTransformCommand : public hknpApiCommand
{
    hknpActivationBehavior::Enum m_activationBehavior;
    hkTransformf m_transform;
};
struct hknpSetBodyPositionCommand : public hknpApiCommand
{
    hknpActivationBehavior::Enum m_activationBehavior;
    hkVector4f m_position;
};
struct hknpSetBodyOrientationCommand : public hknpApiCommand
{
    hknpWorld::PivotLocation m_pivot;
    hknpActivationBehavior::Enum m_activationBehavior;
    hkQuaternionf m_orientation;
};
struct hknpVectorCommand : public hknpApiCommand
{
    hkVector4f m_vector0;
    hkVector4f m_vector1;
};
struct hknpFloatCommand : public hknpApiCommand
{
    float m_value;
    hkVector4f m_vector;
};
struct hknpSetBodyMotionCommand : public hknpApiCommand
{
    hknpMotionId m_motionId;
    hkEnum<hknpWorld::RebuildCachesMode, hkUint8> m_cacheBehavior;
};
struct hknpSetBodyShapeCommand : public hknpApiCommand
{
    char m_pad0c[4];
    const hknpShape* m_shape;
};
struct hknpSetBodyMotionPropertiesCommand : public hknpApiCommand
{
    hknpMotionPropertiesId m_motionPropertiesId;
};
struct hknpSetBodyMaterialCommand : public hknpApiCommand
{
    hknpMaterialId m_materialId;
    hkEnum<hknpWorld::RebuildCachesMode, hkUint8> m_cacheBehavior;
};
struct hknpSetBodyQualityCommand : public hknpApiCommand
{
    hknpBodyQualityId m_qualityId;
    hkEnum<hknpWorld::RebuildCachesMode, hkUint8> m_cacheBehavior;
};
struct hknpBoolCommand : public hknpApiCommand
{
    hkBool m_value;
};
struct hknpSetBodyCollisionFilterInfoCommand : public hknpApiCommand
{
    hkUint32 m_collisionFilterInfo;
};
struct hknpSetBodyFlagsCommand : public hknpApiCommand
{
    hkBool m_enable;
    hknpCollisionFlags m_flags;
};
struct hknpSetMaterialValueCommand : public hknpApiCommand
{
    hknpMaterialId m_materialId;
    hkUint16 m_value;
};


class hknpApiCommandProcessor : public hkSecondaryCommandDispatcher
{
public:
    virtual void exec(const hkCommand& command);

    hknpWorld* m_world;
};

// src: PC_PDB_2019 0x14176f830
void hknpApiCommandProcessor::exec(const hkCommand& command)
{
    const hknpApiCommand& apiCommand = static_cast<const hknpApiCommand&>(command);
    if (!m_world->getBody(apiCommand.m_bodyId).isValid())
    {
        return;
    }

    switch (command.m_secondaryType)
    {
    case 0:
        return;
    case 1:
    {
        const hknpAddBodyCommand& c = static_cast<const hknpAddBodyCommand&>(command);
        m_world->addBodies(&c.m_bodyId, 1, c.m_additionMode, c.m_additionFlags);
        break;
    }
    case 2:
        m_world->destroyBodies(&apiCommand.m_bodyId, 1, hknpActivationMode::ACTIVATE);
        break;
    case 3:
        m_world->removeBodies(&apiCommand.m_bodyId, 1, hknpActivationMode::ACTIVATE);
        break;
    case 4:
    {
        const hknpAttachBodyCommand& c = static_cast<const hknpAttachBodyCommand&>(command);
        m_world->attachBodies(c.m_compoundBodyId, &c.m_bodyId, 1, c.m_updateMassProperties);
        break;
    }
    case 5:
    {
        const hknpDetachBodyCommand& c = static_cast<const hknpDetachBodyCommand&>(command);
        m_world->detachBodies(&c.m_bodyId, 1, c.m_updateMassProperties);
        break;
    }
    case 6:
    {
        const hknpSetBodyTransformCommand& c = static_cast<const hknpSetBodyTransformCommand&>(command);
        m_world->setBodyTransform(c.m_bodyId, c.m_transform, c.m_activationBehavior);
        break;
    }
    case 7:
    {
        const hknpSetBodyPositionCommand& c = static_cast<const hknpSetBodyPositionCommand&>(command);
        m_world->setBodyPosition(c.m_bodyId, c.m_position, c.m_activationBehavior);
        break;
    }
    case 8:
    {
        const hknpSetBodyOrientationCommand& c = static_cast<const hknpSetBodyOrientationCommand&>(command);
        m_world->setBodyOrientation(c.m_bodyId, c.m_orientation, c.m_pivot, c.m_activationBehavior);
        break;
    }
    case 9:
    {
        const hknpVectorCommand& c = static_cast<const hknpVectorCommand&>(command);
        m_world->setBodyVelocity(c.m_bodyId, c.m_vector0, c.m_vector1);
        break;
    }
    case 10:
    {
        const hknpVectorCommand& c = static_cast<const hknpVectorCommand&>(command);
        m_world->setBodyLinearVelocity(c.m_bodyId, c.m_vector0);
        break;
    }
    case 11:
    {
        const hknpVectorCommand& c = static_cast<const hknpVectorCommand&>(command);
        m_world->setBodyAngularVelocity(c.m_bodyId, c.m_vector0);
        break;
    }
    case 12:
    {
        const hknpVectorCommand& c = static_cast<const hknpVectorCommand&>(command);
        m_world->applyBodyLinearImpulse(c.m_bodyId, c.m_vector0);
        break;
    }
    case 13:
    {
        const hknpVectorCommand& c = static_cast<const hknpVectorCommand&>(command);
        m_world->applyBodyAngularImpulse(c.m_bodyId, c.m_vector0);
        break;
    }
    case 14:
    {
        const hknpVectorCommand& c = static_cast<const hknpVectorCommand&>(command);
        m_world->applyBodyImpulseAt(c.m_bodyId, c.m_vector0, c.m_vector1);
        break;
    }
    case 15:
    {
        const hknpVectorCommand& c = static_cast<const hknpVectorCommand&>(command);
        m_world->setBodyVelocityAt(c.m_bodyId, c.m_vector0, c.m_vector1);
        break;
    }
    case 16:
    {
        const hknpFloatCommand& c = static_cast<const hknpFloatCommand&>(command);
        m_world->reintegrateBody(c.m_bodyId, c.m_value);
        break;
    }
    case 17:
    {
        const hknpSetBodyMotionCommand& c = static_cast<const hknpSetBodyMotionCommand&>(command);
        m_world->setBodyMotion(c.m_bodyId, c.m_motionId, c.m_cacheBehavior);
        break;
    }
    case 18:
    {
        const hknpFloatCommand& c = static_cast<const hknpFloatCommand&>(command);
        m_world->setBodyMass(c.m_bodyId, c.m_value);
        break;
    }
    case 19:
    {
        const hknpVectorCommand& c = static_cast<const hknpVectorCommand&>(command);
        m_world->setBodyCenterOfMass(c.m_bodyId, c.m_vector0);
        break;
    }
    case 20:
    {
        const hknpSetBodyShapeCommand& c = static_cast<const hknpSetBodyShapeCommand&>(command);
        m_world->setBodyShape(c.m_bodyId, c.m_shape);
        break;
    }
    case 21:
    {
        const hknpSetBodyMotionPropertiesCommand& c = static_cast<const hknpSetBodyMotionPropertiesCommand&>(command);
        m_world->setBodyMotionProperties(c.m_bodyId, c.m_motionPropertiesId);
        break;
    }
    case 22:
    {
        const hknpSetBodyMaterialCommand& c = static_cast<const hknpSetBodyMaterialCommand&>(command);
        m_world->setBodyMaterial(c.m_bodyId, c.m_materialId, c.m_cacheBehavior);
        break;
    }
    case 23:
    {
        const hknpSetBodyQualityCommand& c = static_cast<const hknpSetBodyQualityCommand&>(command);
        m_world->setBodyQuality(c.m_bodyId, c.m_qualityId, c.m_cacheBehavior);
        break;
    }
    case 24:
    {
        const hknpBoolCommand& c = static_cast<const hknpBoolCommand&>(command);
        hknpWorld* world = m_world;
        if (c.m_value)
        {
            world->activateBody(c.m_bodyId);
        }
        else
        {
            world->m_deactivationManager->forceIslandOfBodyToDeactivate(c.m_bodyId);
        }
        break;
    }
    case 25:
    {
        const hknpSetBodyCollisionFilterInfoCommand& c = static_cast<const hknpSetBodyCollisionFilterInfoCommand&>(command);
        m_world->setBodyCollisionFilterInfo(c.m_bodyId, c.m_collisionFilterInfo, hknpWorld::REBUILD_COLLISION_CACHES);
        break;
    }
    case 26:
    {
        const hknpSetBodyFlagsCommand& c = static_cast<const hknpSetBodyFlagsCommand&>(command);
        hknpWorld* world = m_world;
        if (c.m_enable)
        {
            world->enableBodyFlags(c.m_bodyId, c.m_flags, hknpWorld::REBUILD_COLLISION_CACHES);
        }
        else
        {
            world->disableBodyFlags(c.m_bodyId, c.m_flags, hknpWorld::REBUILD_COLLISION_CACHES);
        }
        break;
    }
    case 27:
        m_world->rebuildBodyCollisionCaches(apiCommand.m_bodyId);
        break;
    case 28:
        m_world->updateBodyCollisionCaches(apiCommand.m_bodyId);
        break;
    case 29:
    {
        const hknpBoolCommand& c = static_cast<const hknpBoolCommand&>(command);
        m_world->setBodyDeactivationEnabled(c.m_bodyId, c.m_value);
        break;
    }
    case 30:
    {
        const hknpFloatCommand& c = static_cast<const hknpFloatCommand&>(command);
        m_world->setBodyCollisionLookAheadDistance(c.m_bodyId, c.m_value, c.m_vector);
        break;
    }
    case 40:
    {
        const hknpVectorCommand& c = static_cast<const hknpVectorCommand&>(command);
        m_world->setGravity(c.m_vector0);
        break;
    }
    case 41:
    {
        const hknpSetMaterialValueCommand& c = static_cast<const hknpSetMaterialValueCommand&>(command);
        hknpWorld* world = m_world;
        hknpMaterial material = world->getMaterialLibrary()->getEntry(c.m_materialId);
        material.m_triggerManifoldTolerance = c.m_value;
        world->accessMaterialLibrary()->updateEntry(c.m_materialId, material);
        break;
    }
    case 42:
    {
        const hknpSetMaterialValueCommand& c = static_cast<const hknpSetMaterialValueCommand&>(command);
        hknpWorld* world = m_world;
        hknpMaterial material = world->getMaterialLibrary()->getEntry(c.m_materialId);
        material.m_softContactSeperationVelocity = c.m_value;
        world->accessMaterialLibrary()->updateEntry(c.m_materialId, material);
        break;
    }
    case 50:
        return;
    }
}
}   // namespace ns_hknpApiCommandProcessor_exec

// @f4 0x141770ad0  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:187
namespace ns_hknpSetMaterialFrictionCommand_executeCommand {
// src: PC_PDB_2019 0x141770ad0  hknpSetMaterialFrictionCommand::executeCommand (Havok 2014.1, hknpApiCommands)



class hknpMaterialLibrary
{
public:
    __forceinline const hknpMaterial& getEntry(hknpMaterialId id) const { return m_entries[id.value()]; }
    void updateEntry(hknpMaterialId id, const hknpMaterial& material);

    hkUint8 m_pad0[0x28];
    hknpMaterial* m_entries;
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

class hknpWorld
{
public:
    __forceinline void checkNotInSimulation() const
    {
        hknpReadScope scope(m_threadSafetyCheck);
    }

    __forceinline const hknpMaterialLibrary* getMaterialLibrary() const
    {
        hknpReadScope scope(m_threadSafetyCheck);
        return m_materialLibrary;
    }

    __forceinline hknpMaterialLibrary* accessMaterialLibrary()
    {
        hknpWriteScope scope(m_threadSafetyCheck);
        checkNotInSimulation();
        return m_materialLibrary;
    }

    hkUint8 m_pad0[0x5c8];
    hknpMaterialLibrary* m_materialLibrary;
    hkUint8 m_pad1[0x690 - 0x5d0];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpSetMaterialFrictionCommand
{
public:
    void executeCommand(hknpWorld* world) const;

    hkUint8 m_header[0xc];
    hknpMaterialId m_materialId;
    hkHalf m_dynamicFriction;
};

void hknpSetMaterialFrictionCommand::executeCommand(hknpWorld* world) const
{
    hknpMaterial material = world->getMaterialLibrary()->getEntry(m_materialId);
    material.m_dynamicFriction = m_dynamicFriction;
    world->accessMaterialLibrary()->updateEntry(m_materialId, material);
}
}   // namespace ns_hknpSetMaterialFrictionCommand_executeCommand

// @f4 0x141770b90  Havok/physics/physics/dynamics/world/commands/hknpCommands.inl:194
namespace ns_hknpSetMaterialRestitutionCommand_executeCommand {
// src: PC_PDB_2019 0x141770b90  hknpSetMaterialRestitutionCommand::executeCommand (Havok 2014.1, hknpApiCommands)



class hknpMaterialLibrary
{
public:
    __forceinline const hknpMaterial& getEntry(hknpMaterialId id) const { return m_entries[id.value()]; }
    void updateEntry(hknpMaterialId id, const hknpMaterial& material);

    hkUint8 m_pad0[0x28];
    hknpMaterial* m_entries;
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

class hknpWorld
{
public:
    __forceinline void checkNotInSimulation() const
    {
        hknpReadScope scope(m_threadSafetyCheck);
    }

    __forceinline const hknpMaterialLibrary* getMaterialLibrary() const
    {
        hknpReadScope scope(m_threadSafetyCheck);
        return m_materialLibrary;
    }

    __forceinline hknpMaterialLibrary* accessMaterialLibrary()
    {
        hknpWriteScope scope(m_threadSafetyCheck);
        checkNotInSimulation();
        return m_materialLibrary;
    }

    hkUint8 m_pad0[0x5c8];
    hknpMaterialLibrary* m_materialLibrary;
    hkUint8 m_pad1[0x690 - 0x5d0];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpSetMaterialRestitutionCommand
{
public:
    void executeCommand(hknpWorld* world) const;

    hkUint8 m_header[0xc];
    hknpMaterialId m_materialId;
    hkHalf m_restitution;
};

void hknpSetMaterialRestitutionCommand::executeCommand(hknpWorld* world) const
{
    hknpMaterial material = world->getMaterialLibrary()->getEntry(m_materialId);
    material.m_restitution = m_restitution;
    world->accessMaterialLibrary()->updateEntry(m_materialId, material);
}
}   // namespace ns_hknpSetMaterialRestitutionCommand_executeCommand
