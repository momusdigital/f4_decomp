// hknpConstraintManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"

class hkBool;
class hknpConstraint;
class hknpWorld;

class hknpConstraintManager
{
public:
    hkBool relocateConstraintBuffer(hknpConstraint *, unsigned int);
    int freeDestroyedConstraintIds();
    unsigned int getNumAllocatedConstraints() const;
    void rebuildFreeList();
    void checkConsistency() const;

    hknpWorld *m_world;   // 0x0
    hknpConstraint *m_constraintBuffer;   // 0x8
    unsigned int m_capacity;   // 0x10
    hkBool m_constraintBufferIsUserOwned;   // 0x14
    __declspec(align(4)) uint8_t m_firstDestroyedConstraintId[0x4];   // hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>, 0x18
    __declspec(align(4)) uint8_t m_firstFreeConstraintId[0x4];   // hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>, 0x1c
    unsigned int m_numAllocatedConstraints;   // 0x20
    unsigned int m_numDestroyedConstraints;   // 0x24
    __declspec(align(4)) uint8_t m_peakConstraintId[0x4];   // hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>, 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool isFull() const;
};   // 0x30
