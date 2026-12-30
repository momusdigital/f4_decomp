// hkbnpPhysicsInterface: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "hknpCollisionTypes.h"
#include "shared/hkbnpRefCountedId.h"
#include "types/hkMultiThreadCheck.h"
#include "types/hkbPhysicsInterface.h"

class hkBlockStreamAllocator;
class hkBool;
class hkCriticalSection;
class hkQsTransformf;
class hkReferencedObject;
class hkRootLevelContainer;
struct hkSimplePropertyValue;
class hkTaskQueue;
class hkThreadPool;
class hkVector4f;
class hkbCharacterController;
struct hkbCharacterControllerInstanceSetup;
struct hkbCharacterControllerSetup;
class hkbCharacterSetup;
struct hkbConstraintInstanceSetup;
struct hkbConstraintSetup;
class hkbRagdollInterface;
struct hknpBodyCinfo;
struct hknpBodyId;
class hknpWorld;

class hkbnpPhysicsInterface : public hkbPhysicsInterface
{
public:
    virtual ~hkbnpPhysicsInterface();
    virtual void addEntity(hkReferencedObject *);
    virtual void removeEntity(hkReferencedObject *);
    virtual void destroyEntity(hkReferencedObject *);
    hknpWorld *getWorld() const;
    hkbnpRefCountedId<hknpBodyId> *createHandle(hknpBodyId) const;
    void onBodyDestroyedSignal(hknpWorld *, hknpBodyId);
    void onBodyCreatedSignal(hknpWorld *, const hknpBodyCinfo *, hknpBodyId);
    virtual hkbRagdollInterface *createRagdollInterface(const hkbCharacterSetup *, const hkRootLevelContainer &) const;
    virtual hkbCharacterController *createCharacterController(const hkbCharacterControllerSetup &, const hkbCharacterControllerInstanceSetup &) const;
    virtual hkBool castRay(const hkVector4f &, const hkVector4f &, unsigned int, float &, hkVector4f &);
    virtual hkBool castRay(const hkVector4f &, const hkVector4f &, float &, hkVector4f &);
    virtual hkBool isRigidBodyInWorld(hkReferencedObject *) const;
    virtual void getGravity(hkVector4f &) const;
    virtual void getRigidBodyCenterOfMassImpl(hkReferencedObject *, hkVector4f &) const;
    virtual void setRigidBodyTransformImpl(hkReferencedObject *, const hkQsTransformf &) const;
    virtual void getRigidBodyTransformImpl(hkReferencedObject *, hkQsTransformf &) const;
    virtual void getRigidBodyFutureTransformImpl(hkReferencedObject *, float, hkQsTransformf &) const;
    virtual void setRigidBodyAngularVelocityImpl(hkReferencedObject *, const hkVector4f &) const;
    virtual void getRigidBodyAngularVelocityImpl(hkReferencedObject *, hkVector4f &) const;
    virtual void setRigidBodyLinearVelocityImpl(hkReferencedObject *, const hkVector4f &) const;
    virtual void getRigidBodyLinearVelocityImpl(hkReferencedObject *, hkVector4f &) const;
    virtual int getRigidBodyTypeImpl(hkReferencedObject *) const;
    virtual void setRigidBodyTypeImpl(hkReferencedObject *, int, hkbRagdollInterface *) const;
    virtual unsigned int getRigidBodyCollisionFilterInfoImpl(hkReferencedObject *) const;
    virtual void setRigidBodyCollisionFilterInfoImpl(hkReferencedObject *, unsigned int) const;
    virtual void disableRigidBodyCollisionImpl(hkReferencedObject *, hkReferencedObject *, int) const;
    virtual hkSimplePropertyValue getRigidBodyPropertyImpl(hkReferencedObject *, unsigned short) const;
    virtual void setRigidBodyPropertyImpl(hkReferencedObject *, unsigned short, hkSimplePropertyValue) const;
    virtual hkReferencedObject *createConstraintImpl(const hkbConstraintSetup &, const hkbConstraintInstanceSetup &);
    void init(hknpWorld *, hkTaskQueue *, hkThreadPool *, hkBlockStreamAllocator *);
    void cleanUpHandles();

    __declspec(align(8)) uint8_t m_world[0x8];   // hkRefPtr<hknpWorld>, 0x18
    __declspec(align(8)) uint8_t m_taskQueue[0x8];   // hkRefPtr<hkTaskQueue>, 0x20
    __declspec(align(8)) uint8_t m_threadPool[0x8];   // hkRefPtr<hkThreadPool>, 0x28
    __declspec(align(8)) uint8_t m_stepLocalAllocator[0x8];   // hkRefPtr<hkBlockStreamAllocator>, 0x30
    hkMultiThreadCheck m_multiThreadCheck;   // 0x38
    hkCriticalSection *m_criticalSection;   // 0x48
    __declspec(align(8)) uint8_t m_newRbHandles[0x10];   // hkArray<hkbnpRefCountedId<hknpBodyId> *,hkContainerHeapAllocator>, 0x50
    __declspec(align(8)) uint8_t m_newConstraintHandles[0x10];   // hkArray<hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >, 0x60
    __declspec(align(8)) uint8_t m_referencedRbHandles[0x10];   // hkArray<hkbnpRefCountedId<hknpBodyId> *,hkContainerHeapAllocator>, 0x70
    __declspec(align(8)) uint8_t m_referencedConstraintHandles[0x10];   // hkArray<hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >, 0x80
    __declspec(align(8)) uint8_t m_referencedBodiesLocalFrames[0x10];   // hkArray<hkRefPtr<hkReferencedObject const >,hkContainerHeapAllocator>, 0x90
};   // 0xa0
