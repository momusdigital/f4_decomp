// hkbRagdollInterface: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkQsTransformf;
class hkReferencedObject;
struct hkResult;
class hkaSkeleton;
class hkbPhysicsInterface;

class hkClass;
class hkbRagdollInterface : public hkReferencedObject
{
public:
    virtual ~hkbRagdollInterface();
    virtual bool isInWorld() const;
    virtual hkbRagdollInterface *clone() const;
    virtual void scaleBy(float);
    virtual hkReferencedObject *getRigidBodyOfBone(int) const;
    virtual hkReferencedObject *getConstraintOfBone(int) const;
    virtual void updateConstraints();
    virtual const hkaSkeleton *getSkeleton() const;
    virtual void setSkeleton(hkaSkeleton *);
    virtual void getPoseWorldSpace(hkQsTransformf *) const;
    virtual void setPoseWorldSpace(const hkQsTransformf *);
    virtual void addToWorld(hkbPhysicsInterface *) const;
    virtual void removeFromWorld() const;
    virtual void setRigidBodyDisabled(hkReferencedObject *, bool);
    virtual bool isRigidBodyDisabled(hkReferencedObject *) const;
    virtual bool isAnyRigidBodyDisabled() const;
    virtual bool isBoneDisabled(int) const;
    virtual hkResult addRagdollToWorld(hkbPhysicsInterface *);
    virtual void setDisabledRigidBodiesSize(short);
    virtual int getDisabledRigidBodySize() const;
    short getNumBones() const;
    int getBoneIndexOfRigidBody(hkReferencedObject *) const;
    void getPoseModelSpace(hkQsTransformf *, const hkQsTransformf &) const;
    void setPoseModelSpace(hkQsTransformf *, const hkQsTransformf &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x10
