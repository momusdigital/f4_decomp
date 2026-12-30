// hkbnpSerializedRagdollInterface: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbRagdollInterface.h"

class hkQsTransformf;
class hkReferencedObject;
class hkaSkeleton;
class hkbPhysicsInterface;
class hkbRagdollInterface;
class hknpRagdollData;

class hkbnpSerializedRagdollInterface : public hkbRagdollInterface
{
public:
    virtual ~hkbnpSerializedRagdollInterface();
    virtual hkbRagdollInterface *clone() const;
    virtual const hkaSkeleton *getSkeleton() const;
    virtual void getPoseWorldSpace(hkQsTransformf *) const;
    virtual void setPoseWorldSpace(const hkQsTransformf *);
    virtual void addToWorld(hkbPhysicsInterface *) const;
    virtual void removeFromWorld() const;
    virtual void setRigidBodyDisabled(hkReferencedObject *, bool);
    virtual bool isAnyRigidBodyDisabled() const;
    virtual int getDisabledRigidBodySize() const;

    hknpRagdollData *pRagdollData;   // 0x10
};   // 0x18
