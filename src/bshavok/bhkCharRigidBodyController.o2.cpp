// Functions of bshavok/bhkCharRigidBodyController in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkCharRigidBodyController
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
extern "C" __declspec(align(16)) const int hkVector4fComparison_maskToComparison_bhkCharRigidBodyController[16 * 4];

// @f4 0x141dc9c30  bshavok/bhkCharRigidBodyController.cpp:1031
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_bhkCharRigidBodyController_filterContactPoint {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkCharRigidBodyController
   // the float comparison mask table

extern unsigned int bhkCharacterController_uiBumperMaterialIDS;   // a material id compared with the character shape material  // src: reasoned

class bhkCharacterController;
class hknpBSWorld;
class hknpWorld;

// src: reasoned (hk2014 hknpBodyId)
struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
};

// src: reasoned (hk2014 hkContactPoint)
class hkContactPoint
{
public:
    hkVector4f m_position;           // 00
    hkVector4f m_separatingNormal;   // 10
};

// src: reasoned (hk2014 hknpBody, the fields read here)
struct hknpBody
{
    hkUint8 m_transform[0x40];       // 00
    hkUint32 m_flags;                // 40
    hkUint32 m_collisionFilterInfo;  // 44
    hkUint8 m_unk48[0x18];
    hknpBodyId m_id;                 // 60
    hkUint8 m_unk64[0x2c];
};


// src: reasoned (the fields read here)
class hknpBSWorld
{
public:
    hkUint8 m_unk00[0x20];
    hkArray<hknpBody> m_bodies;                   // 20
    hkUint8 m_unk30[0x660];
    hknpThreadSafetyCheck m_threadSafetyCheck;    // 690
};

class bhkWorld
{
public:
    bool IsCharacterRegisteredForNextUpdate(bhkCharacterController& arController);

    hkUint8 m_unk00[0x60];
    hknpBSWorld* m_pWorld;   // 60  src: reasoned
};

class hknpCharacterRigidBodyListener;

class hknpCharacterRigidBody : public hkReferencedObject
{
public:
    enum ContactType
    {
    };

    struct ContactPointInfo
    {
        hkContactPoint m_contactPoint;                             // 00
        hknpBodyId m_otherBodyId;                                  // 20
        float m_stickyFactor;                                      // 24
        unsigned int m_characterShapeKey;                          // 28
        unsigned int m_otherBodyShapeKey;                          // 2c
        hkEnum<ContactType, unsigned char> m_contactType;          // 30
        hkDebugOnlyMember<hkBool> m_debugWasOtherBodyRemoved;      // 31
    };

    hknpBodyId m_bodyId;                                // 10
    const hknpShape* m_shape;                           // 18
    hknpWorld* m_world;                                 // 20
    hknpCharacterRigidBodyListener* m_listener;         // 28
    hkVector4f m_up;                                    // 30
    float m_maxSlopeCosine;                             // 40
    float m_maxSpeedForSimplexSolver;                   // 44
    float m_supportDistance;                            // 48
    float m_hardSupportDistance;                        // 4c
    hkVector4f m_acceleration;                          // 50
    float m_maxForce;                                   // 60
    hkArray<ContactPointInfo> m_manifold;               // 68
};

// src: reasoned (the game's character rigid body keeps the step and dynamic-body contacts of the frame)
class hknpBSCharacterRigidBody : public hknpCharacterRigidBody
{
public:
    hkArray<ContactPointInfo> m_stepContacts;           // 80
    hkArray<ContactPointInfo> m_dynamicContacts;        // 90
};

// src: reasoned (the proxy contact handed to IsStep)
class hknpCharacterProxy
{
public:
    struct Contact
    {
        hkVector4f m_position;       // 00
        hkVector4f m_normal;         // 10
        float m_unk20;               // 20
        float m_distance;            // 24
        hknpBodyId m_bodyId;         // 28
        hkUint32 m_shapeKey;         // 2c
        hkUint32 m_characterShapeKey;      // 30
        hkUint32 m_collisionFilterInfo;    // 34
    };
};

// src: reasoned (listener told about each step contact)
class bhkICharOrientationController
{
public:
    virtual void v00();
    virtual void SetSizeImpl();
    virtual void UpdateSupportQueryLocationsImpl();
    virtual void OnStepContact(const hknpCharacterProxy::Contact& arContact);   // 18
};

class hknpCharacterRigidBodyListener
{
public:
    virtual ~hknpCharacterRigidBodyListener();
    virtual void v01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual unsigned int filterContactPoint(hknpCharacterRigidBody* apCharacterRB, hknpCharacterRigidBody::ContactPointInfo& arContactInOut);
    hkUint8 m_unk08[0x8];
};

class bhkCharacterController
{
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v03();
    virtual void v04();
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
    virtual void SetSceneGraphObject();
    virtual void UpdateWorldData();
    virtual void Initialize();
    virtual void Convert();
    virtual void LockMotionImpl();
    virtual void CreateInstance();
    virtual void AddToWorld();
    virtual void RemoveFromWorld();
    virtual void SetCollisionFilterInfo();
    virtual void GetKeepDistanceImpl();
    virtual void InitPhysicsSystemImpl();
    virtual void GetPositionImpl();
    virtual void SetPositionImpl();
    virtual void GetPredictedPositionImpl();
    virtual void ClearPreviousStepCachedDataImpl();
    virtual void GetTransformImpl();
    virtual void SetTransformImpl();
    virtual void GetLinearVelocityImpl();
    virtual void SetLinearVelocityImpl();
    virtual void CheckPenetrationImpl();
    virtual void IntegrateStepImpl();
    virtual void FinishMoveImpl();
    virtual void CheckSupportImpl();
    virtual void SetWorldImpl();
    virtual bhkWorld* GetbhkWorld() const;   // 200  src: reasoned

    hknpShape* GetShape() const;

protected:
    static bhkCharacterController* GetCharController(const hknpBSWorld* apWorld, const hknpBodyId& arBodyId);
    bool IsStep(const hknpCharacterProxy::Contact& arContact);

public:
    hkUint8 m_unk08[0x260];
    bhkICharOrientationController* pStepListener;   // 268  src: reasoned
    hkUint8 m_unk270[0x90];
    hkUint32 uiFlags;                          // 300  src: reasoned
    hkUint8 m_unk304[0x114];
    float fStepNormalLimit;                    // 418  src: reasoned
    hkUint8 m_unk41c[0x34];
};

namespace bhkUtilFunctions
{
    unsigned int GetMaterialForShape(const hknpShape* apShape, unsigned int auiShapeKey);
}

class bhkCharRigidBodyController : public bhkCharacterController, public hknpCharacterRigidBodyListener
{
public:
    virtual unsigned int filterContactPoint(hknpCharacterRigidBody* apCharacterRB, hknpCharacterRigidBody::ContactPointInfo& arContactInOut);
};

// src: PC_PDB_2019 0x141dc9c30
unsigned int bhkCharRigidBodyController::filterContactPoint(hknpCharacterRigidBody* apCharacterRB, hknpCharacterRigidBody::ContactPointInfo& arContactInOut)
{
    bool bAccept = true;
    hknpBSWorld* pWorld = GetbhkWorld()->m_pWorld;
    const int iBodyIndex = arContactInOut.m_otherBodyId.m_serialAndIndex;
    pWorld->m_threadSafetyCheck.acquireReadAccess();
    const hknpBody& rOtherBody = pWorld->m_bodies[iBodyIndex];
    pWorld->m_threadSafetyCheck.releaseReadAccess();

    hknpBSCharacterRigidBody* pCharRB = static_cast<hknpBSCharacterRigidBody*>(apCharacterRB);
    const bool bOtherIsCharacter = (rOtherBody.m_collisionFilterInfo & 0x7f) == 30;
    const bool bSkipContactFilter = (uiFlags >> 17) & 1;
    if (!bSkipContactFilter && GetbhkWorld()->IsCharacterRegisteredForNextUpdate(*this))
    {
        const bool bIgnoreCharacters = (uiFlags >> 27) & 1;
        if (bIgnoreCharacters)
        {
            if (bOtherIsCharacter || (rOtherBody.m_collisionFilterInfo & 0x7f) == 33)
                bAccept = false;
        }
        else if (bOtherIsCharacter)
        {
            bhkCharacterController* pOther = GetCharController(pWorld, rOtherBody.m_id);
            if (pOther)
            {
                const bool bOtherIgnoresCharacters = (pOther->uiFlags >> 27) & 1;
                if (bOtherIgnoresCharacters)
                    bAccept = false;
            }
        }

        if (bAccept)
        {
            if (!(rOtherBody.m_flags & 5))
            {
                bAccept = false;
                if (arContactInOut.m_otherBodyId.m_serialAndIndex != 0x7fffffff)
                    pCharRB->m_dynamicContacts.pushBack(arContactInOut);
            }
            else if (fStepNormalLimit > arContactInOut.m_contactPoint.m_separatingNormal(2))
            {
                hknpCharacterProxy::Contact proxyContact;
                proxyContact.m_position = arContactInOut.m_contactPoint.m_position;
                proxyContact.m_normal = arContactInOut.m_contactPoint.m_separatingNormal;
                proxyContact.m_bodyId = arContactInOut.m_otherBodyId;
                proxyContact.m_characterShapeKey = arContactInOut.m_characterShapeKey;
                proxyContact.m_distance = arContactInOut.m_contactPoint.m_separatingNormal(3);
                proxyContact.m_shapeKey = arContactInOut.m_otherBodyShapeKey;
                proxyContact.m_collisionFilterInfo = rOtherBody.m_collisionFilterInfo;
                if (IsStep(proxyContact))
                {
                    pCharRB->m_stepContacts.pushBack(arContactInOut);
                    pStepListener->OnStepContact(proxyContact);
                    bAccept = false;
                }
            }
        }
    }

    if (bAccept)
    {
        const unsigned int uiShapeKey = arContactInOut.m_characterShapeKey;
        if (uiShapeKey != 0xffffffff && apCharacterRB && apCharacterRB->m_world)
        {
            const unsigned int uiCharacterMaterial = bhkCharacterController_uiBumperMaterialIDS;
            if (bhkUtilFunctions::GetMaterialForShape(GetShape(), uiShapeKey) == uiCharacterMaterial
                && (rOtherBody.m_collisionFilterInfo & 0x7f) != 30)
                bAccept = false;
        }
    }
    return bAccept;
}
}   // namespace ns_bhkCharRigidBodyController_filterContactPoint
#pragma pop_macro("HK_MASKTOCMP_F")
