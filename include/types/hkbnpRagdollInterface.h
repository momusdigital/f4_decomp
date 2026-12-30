// hkbnpRagdollInterface: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkbRagdollInterface.h"

class hkReferencedObject;
struct hkResult;
class hkbPhysicsInterface;
class hkbRagdollInterface;
struct hknpBodyId;
class hknpPhysicsSystemData;
class hknpRagdollData;

class hkClass;
class hkbnpPhysicsInterface;
class hkbnpRagdollInterface : public hkbRagdollInterface
{
public:
    virtual ~hkbnpRagdollInterface();
    virtual hkbRagdollInterface *clone() const;
    virtual void scaleBy(float);
    virtual void updateConstraints();
    virtual void addToWorld(hkbPhysicsInterface *) const;
    hknpRagdollData *getRagdollData() const;
    void setRigidBodyDisabled(hknpBodyId, bool);
    virtual void setRigidBodyDisabled(hkReferencedObject *, bool);
    bool isRigidBodyDisabled(hknpBodyId) const;
    virtual bool isRigidBodyDisabled(hkReferencedObject *) const;
    virtual bool isAnyRigidBodyDisabled() const;
    virtual hkResult addRagdollToWorld(hkbPhysicsInterface *);
    float getOriginalMassOfBody(hknpBodyId) const;
    void setAddedToWorld(bool);
    void scalePhysicsData(hknpPhysicsSystemData *, float);
    void cacheRigidBodyHandles();

    __declspec(align(8)) uint8_t m_physicsInterface[0x8];   // hkRefPtr<hkbnpPhysicsInterface>, 0x10
    __declspec(align(8)) uint8_t m_ragdoll[0x8];   // hkRefPtr<hknpRagdoll>, 0x18
    __declspec(align(8)) uint8_t m_scaledObjects[0x10];   // hkArray<hkReferencedObject *,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_rigidBodyHandles[0x10];   // hkArray<hkRefPtr<hkReferencedObject>,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_disabledRigidBodies[0x18];   // hkBitField, 0x40
    hkBool m_addedToWorld;   // 0x58

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
    hkbnpPhysicsInterface *getPhysicsInterface() const;
};   // 0x60
