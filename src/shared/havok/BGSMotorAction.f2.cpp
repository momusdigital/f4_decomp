// Functions of shared/havok/BGSMotorAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "types/hknpActionManager.h"
#include "types/hknpBodyIdBaseDiscriminant.h"

// @f4 0x14005b300  shared/havok/BGSMotorAction.cpp:62
namespace ns_BGSMotorAction_Action_applyAction {
// src: PC_PDB_2019 0x14005b300 (function name and the parameter names)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and template argument names of the stand-in types,
// and the layouts of the stand-in types whose members are named; untouched ranges are gaps named by their offset);
// the hknp classes are in source files the Havok 2014.1.0 SDK does not ship

class hknpWorld;



// src: PDB 1.10.155 (class hknpAction: the enumeration Result, the virtual slots, m_userData)
class hknpAction : public hkReferencedObject
{
public:
    enum Result
    {
        RESULT_OK = 0,
        RESULT_REMOVE = 1
    };

    virtual ~hknpAction();
    virtual void getBodies(const hknpBodyId*& arBodies, int& aNumBodies) const = 0;
    virtual void removeBody(hknpBodyId aBodyId);
    virtual Result applyAction(hknpWorld* apWorld, float aDeltaTime) = 0;
    virtual void onActionAdded(hknpActionManager* apActionManager);
    virtual void onActionRemoved(hknpActionManager* apActionManager);
    virtual void onWorldShifted(const hkVector4f& aTranslation);

    unsigned __int64 m_userData;
};

// src: PDB 1.10.155 (class hknpUnaryAction: the constructor, the overrides, m_bodyId)
class hknpUnaryAction : public hknpAction
{
public:
    hknpUnaryAction(hknpBodyId aBodyId);

    virtual void getBodies(const hknpBodyId*& arBodies, int& aNumBodies) const;
    virtual void removeBody(hknpBodyId aBodyId);

    hknpBodyId m_bodyId;
};


// src: PDB 1.10.155 (class hknpBody: the three helpers, the members used at their offsets)
class hknpBody
{
public:
    unsigned int isValid() const { return m_flags.anyIsSet(3); }
    unsigned int isAddedToWorld() const { return m_broadPhaseId + 1; }
    unsigned int isActive() const { return m_flags.anyIsSet(8); }

    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    uint8_t unknown048[0x6c - 0x48];
    unsigned int m_broadPhaseId;
    uint8_t unknown070[0x90 - 0x70];
};

// src: PDB 1.10.155 (class hknpThreadSafetyCheck: the nested Accessor and the four access methods)
class hknpThreadSafetyCheck
{
public:
    template <int T0>
    struct Accessor
    {
        Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner)
        {
            if (T0)
                m_owner.acquireReadAccess();
            else
                m_owner.acquireWriteAccess();
        }
        ~Accessor()
        {
            if (T0)
                m_owner.releaseReadAccess();
            else
                m_owner.releaseWriteAccess();
        }

        hknpThreadSafetyCheck& m_owner;
    };

    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    uint8_t unknown000[0x38];
};

// src: PDB 1.10.155 (class hknpBodyManager: the members used)
class hknpBodyManager
{
public:
    hknpWorld* m_world;
    struct hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    uint8_t unknown020[0xc8 - 0x20];
};

// src: PDB 1.10.155 (class hknpWorld: the helpers, the methods used, the members used at their offsets)
class hknpWorld
{
public:
    __forceinline unsigned int isBodyValid(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<1> readAccess(m_threadSafetyCheck);
        return (bodyId.isValid() &&
                bodyId.valueUnchecked() < static_cast<unsigned int>(m_bodyManager.m_bodies.getCapacity()) &&
                m_bodyManager.m_bodies[static_cast<int>(bodyId.value())].isValid()) ? 1 : 0;
    }

    const hknpBody& getBodyUnchecked(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<1> readAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[static_cast<int>(bodyId.valueUnchecked())];
    }

    void setBodyAngularVelocity(hknpBodyId bodyId, const hkVector4f& angularVelocity);
    void activateBody(hknpBodyId bodyId);
    void getBodyAngularVelocity(hknpBodyId bodyId, hkVector4f& angularVelocity) const;
    void applyBodyAngularImpulse(hknpBodyId bodyId, const hkVector4f& angularImpulse);

    uint8_t unknown000[0x10];
    hknpBodyManager m_bodyManager;
    uint8_t unknown0d8[0x690 - 0xd8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    uint8_t unknown6c8[0x6d0 - 0x6c8];
};

// src: PDB 1.10.155 (the function-local static initV of applyAction and its guard; the human static form does not bind)
extern hkVector4f BGSMotorAction_Action_applyAction_initV;
extern unsigned int BGSMotorAction_Action_applyAction_local_static_guard;

namespace BGSMotorAction
{
    // src: PDB 1.10.155 (class, base, members and methods)
    class Action : public hknpUnaryAction
    {
    public:
        virtual ~Action();
        virtual hknpAction::Result applyAction(hknpWorld* apWorld, float aDeltaTime);

        hkVector4f VelForce;
        bool bOn;
        bool bAttached;
    };
}

hknpAction::Result BGSMotorAction::Action::applyAction(hknpWorld* apWorld, float aDeltaTime)
{
    if (bOn && apWorld->isBodyValid(m_bodyId))
    {
        const hknpBody& body = apWorld->getBodyUnchecked(m_bodyId);
        if (body.isAddedToWorld())
        {
            const float w = VelForce(3); // Q14: the VelForce w component, kept for the bytes (the PDB lists no such local)
            if (fabsf(w) > 0.0001f)
            {
                hkVector4f v;
                if (!body.isActive())
                {
                    if ((BGSMotorAction_Action_applyAction_local_static_guard & 1) == 0)
                    {
                        BGSMotorAction_Action_applyAction_initV = hkVector4f(0.0f, 0.0f, 0.21991148f, 0.0f);
                        BGSMotorAction_Action_applyAction_local_static_guard |= 1;
                    }
                    if (w < 0.0f)
                        v.setNeg<3>(BGSMotorAction_Action_applyAction_initV);
                    else
                        v = BGSMotorAction_Action_applyAction_initV;
                    apWorld->setBodyAngularVelocity(m_bodyId, v);
                    apWorld->activateBody(m_bodyId);
                }

                hkVector4f currentVel;
                apWorld->getBodyAngularVelocity(m_bodyId, currentVel);
                currentVel.setAbs(currentVel);
                v.setSelect(currentVel.less(VelForce), VelForce, hkVector4f::getConstant<HK_QUADREAL_0>());

                hkVector4f imp;
                imp.setMul(v, hkSimdFloat32(w * aDeltaTime));
                apWorld->applyBodyAngularImpulse(m_bodyId, imp);
            }
        }
    }

    return hknpAction::RESULT_OK;
}
}   // namespace ns_BGSMotorAction_Action_applyAction
