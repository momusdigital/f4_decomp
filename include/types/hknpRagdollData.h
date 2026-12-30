// hknpRagdollData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpPhysicsSystemData.h"

class hknpPhysicsSystemData;

class hkClass;
class hknpRagdollData : public hknpPhysicsSystemData
{
public:
    virtual ~hknpRagdollData();
    void copyPhysicsSystemData(const hknpPhysicsSystemData *);
    virtual void checkConsistency() const;

    __declspec(align(8)) uint8_t m_skeleton[0x8];   // hkRefPtr<hkaSkeleton const >, 0x78
    __declspec(align(8)) uint8_t m_boneToBodyMap[0x10];   // hkArray<int,hkContainerHeapAllocator>, 0x80

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x90
