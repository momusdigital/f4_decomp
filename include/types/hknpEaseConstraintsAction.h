// hknpEaseConstraintsAction: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpArrayAction.h"

class hknpConstraint;
class hknpWorld;

class hknpEaseConstraintsAction : public hknpArrayAction
{
public:
    virtual ~hknpEaseConstraintsAction();
    void loosenConstraints(const hknpWorld &);
    void restoreConstraints(const hknpWorld &, float);
    virtual int applyAction(hknpWorld *, float);
    static int _partiallyRestoreConstraint(const hknpConstraint &, float *, float);

    float m_duration;   // 0x28
    float m_timePassed;   // 0x2c
    __declspec(align(8)) uint8_t m_constraintIds[0x10];   // hkArray<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>,hkContainerHeapAllo, 0x30
    __declspec(align(8)) uint8_t m_originalLimits[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float getDuration() const;
};   // 0x50
