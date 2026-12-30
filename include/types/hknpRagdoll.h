// hknpRagdoll: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpPhysicsSystem.h"

class hkQsTransformf;
class hkaSkeleton;
struct hknpBodyId;

class hknpRagdoll : public hknpPhysicsSystem
{
public:
    virtual ~hknpRagdoll();
    hknpBodyId getBodyOfBone(int) const;
    int getBoneIndexOfBody(hknpBodyId) const;
    const hkaSkeleton *getSkeleton() const;
    void getPoseWorldSpace(hkQsTransformf *, const hkQsTransformf &, const hkQsTransformf *) const;
    void getPoseWorldSpace(hkQsTransformf *) const;
    void setPoseWorldSpace(const hkQsTransformf *);
    void getPoseModelSpace(hkQsTransformf *, const hkQsTransformf &) const;
    void setPoseModelSpace(const hkQsTransformf *, const hkQsTransformf &);
    void setPoseAndVelocitiesModelSpace(const hkQsTransformf *, const hkQsTransformf &, const hkQsTransformf *, const hkQsTransformf &, float);
    void getWorldFromBoneTransform(int, hkQsTransformf &) const;

    __declspec(align(8)) uint8_t m_skeleton[0x8];   // hkRefPtr<hkaSkeleton const >, 0x40
    __declspec(align(8)) uint8_t m_boneToBodyMap[0x10];   // hkArray<int,hkContainerHeapAllocator>, 0x48
};   // 0x58
