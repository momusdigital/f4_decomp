// hkbPhysicsInterface: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "shared/hkbSpatialQueryInterface.h"

class hkBool;
class hkLocalFrame;
class hkQsTransformf;
class hkReferencedObject;
class hkRootLevelContainer;
struct hkSimplePropertyValue;
class hkVector4f;
class hkbCharacterController;
struct hkbCharacterControllerInstanceSetup;
struct hkbCharacterControllerSetup;
class hkbCharacterSetup;
struct hkbConstraintInstanceSetup;
struct hkbConstraintSetup;
class hkbRagdollController;
struct hkbRagdollControllerInstanceSetup;
struct hkbRagdollControllerSetup;
class hkbRagdollInterface;

class hkClass;
class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface
{
public:
    virtual ~hkbPhysicsInterface();
    virtual hkbRagdollInterface *createRagdollInterface(const hkbCharacterSetup *, const hkRootLevelContainer &) const;
    virtual hkbCharacterController *createCharacterController(const hkbCharacterControllerSetup &, const hkbCharacterControllerInstanceSetup &) const;
    virtual hkbRagdollController *createRagdollController(const hkbRagdollControllerSetup &, const hkbRagdollControllerInstanceSetup &) const;
    virtual hkBool isRigidBodyInWorld(hkReferencedObject *) const;
    virtual hkBool isCollisionEnabled(unsigned int, unsigned int) const;
    virtual void getGravity(hkVector4f &) const;
    virtual void step(float);
    virtual void endFrame();
    virtual void getRigidBodyCenterOfMassImpl(hkReferencedObject *, hkVector4f &) const;
    virtual void setRigidBodyTransformImpl(hkReferencedObject *, const hkQsTransformf &) const;
    virtual void getRigidBodyTransformImpl(hkReferencedObject *, hkQsTransformf &) const;
    virtual void getRigidBodyFutureTransformImpl(hkReferencedObject *, float, hkQsTransformf &) const;
    virtual const hkLocalFrame *getRigidBodyLocalFrameImpl(hkReferencedObject *) const;
    virtual void setRigidBodyLinearVelocityImpl(hkReferencedObject *, const hkVector4f &) const;
    virtual void getRigidBodyLinearVelocityImpl(hkReferencedObject *, hkVector4f &) const;
    virtual void setRigidBodyAngularVelocityImpl(hkReferencedObject *, const hkVector4f &) const;
    virtual void getRigidBodyAngularVelocityImpl(hkReferencedObject *, hkVector4f &) const;
    virtual int getRigidBodyTypeImpl(hkReferencedObject *) const;
    virtual void setRigidBodyTypeImpl(hkReferencedObject *, int, hkbRagdollInterface *) const;
    virtual unsigned int getRigidBodyCollisionFilterInfoImpl(hkReferencedObject *) const;
    virtual void setRigidBodyCollisionFilterInfoImpl(hkReferencedObject *, unsigned int) const;
    virtual void disableRigidBodyCollisionImpl(hkReferencedObject *, hkReferencedObject *, int) const;
    virtual hkSimplePropertyValue getRigidBodyPropertyImpl(hkReferencedObject *, unsigned short) const;
    virtual void setRigidBodyPropertyImpl(hkReferencedObject *, unsigned short, hkSimplePropertyValue) const;
    virtual hkReferencedObject *createConstraintImpl(const hkbConstraintSetup &, const hkbConstraintInstanceSetup &);
    virtual void removeConstraintImpl(hkReferencedObject *);
    virtual hkBool castRay(const hkVector4f &, const hkVector4f &, unsigned int, float &, hkVector4f &);
    virtual hkBool castRay(const hkVector4f &, const hkVector4f &, float &, hkVector4f &);
    void getRigidBodyCenterOfMass(hkReferencedObject *, hkVector4f &) const;
    void setRigidBodyTransform(hkReferencedObject *, const hkQsTransformf &) const;
    void getRigidBodyTransform(hkReferencedObject *, hkQsTransformf &) const;
    void getRigidBodyFutureTransform(hkReferencedObject *, float, hkQsTransformf &) const;
    const hkLocalFrame *getRigidBodyLocalFrame(hkReferencedObject *) const;
    void getRigidBodyLinearVelocity(hkReferencedObject *, hkVector4f &) const;
    hkSimplePropertyValue getRigidBodyProperty(hkReferencedObject *, unsigned short) const;
    void setRigidBodyProperty(hkReferencedObject *, unsigned short, hkSimplePropertyValue) const;
    void removeConstraint(hkReferencedObject *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x18
