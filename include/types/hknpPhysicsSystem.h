// hknpPhysicsSystem: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hknpWorld;

class hknpPhysicsSystem : public hkReferencedObject
{
public:
    // src: PC_PDB_2019
    enum Flags
    {
        CLONE_POWERABLE_CONSTRAINT_DATAS = 1,
        FORCE_EXPORTABLE_CONSTRAINTS,
        CREATE_CONSTRAINTS = 4,
        DEFAULT_FLAGS,
    };

    virtual ~hknpPhysicsSystem();
    const hknpWorld *getWorld() const;
    void removeFromWorld();
    void disableCollisionsBetweenConstraintBodies(int);
    void createConstraints(hknpWorld *, int);

    __declspec(align(8)) uint8_t m_data[0x8];   // hkRefPtr<hknpPhysicsSystemData const >, 0x10
    __declspec(align(8)) uint8_t m_world[0x8];   // hkRefPtr<hknpWorld>, 0x18
    __declspec(align(8)) uint8_t m_bodyIds[0x10];   // hkArray<hknpBodyId,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_constraintIds[0x10];   // hkArray<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>,hkContainerHeapAllo, 0x30
};   // 0x40
