// hkaPose: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"

class hkAabb;
class hkBool;
class hkQsTransformf;
class hkaSkeleton;

class hkaPose
{
public:
    // src: PC_PDB_2019
    enum PoseSpace
    {
        MODEL_SPACE,
        LOCAL_SPACE,
    };

    static int getRequiredMemorySize(const hkaSkeleton *);
    const hkaSkeleton *getSkeleton() const;
    const hkQsTransformf &getBoneLocalSpace(int) const;
    const hkQsTransformf &getBoneModelSpace(int) const;
    void setBoneLocalSpace(int, const hkQsTransformf &);
    void setBoneModelSpace(int, const hkQsTransformf &, int);
    void syncLocalSpace() const;
    void syncModelSpace() const;
    hkQsTransformf &accessBoneLocalSpace(int);
    hkQsTransformf &accessBoneModelSpace(int, int);
    void setToReferencePose();
    void enforceSkeletonConstraintsLocalSpace();
    void enforceSkeletonConstraintsModelSpace();
    void getModelSpaceAabb(hkAabb &) const;
    int isFlagOn(int, unsigned int) const;
    void setFlag(int, unsigned int) const;
    void clearFlag(int, unsigned int) const;
    int isFlagOnExplicit(unsigned int, unsigned int) const;
    void setFlagExplicit(unsigned int &, unsigned int) const;
    void clearFlagExplicit(unsigned int &, unsigned int) const;
    void clearInternalFlags() const;
    void makeAllChildrenLocalSpace(int) const;
    void makeFirstChildrenModelSpace(int) const;
    const hkQsTransformf &calculateBoneModelSpace(int) const;
    hkBool checkPoseTransformsValidity() const;

    const hkaSkeleton *m_skeleton;   // 0x0
    __declspec(align(8)) uint8_t m_localPose[0x10];   // hkArray<hkQsTransformf,hkContainerHeapAllocator>, 0x8
    __declspec(align(8)) uint8_t m_modelPose[0x10];   // hkArray<hkQsTransformf,hkContainerHeapAllocator>, 0x18
    __declspec(align(8)) uint8_t m_boneFlags[0x10];   // hkArray<unsigned int,hkContainerHeapAllocator>, 0x28
    hkBool m_modelInSync;   // 0x38
    hkBool m_localInSync;   // 0x39
    __declspec(align(8)) uint8_t m_floatSlotValues[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    hkBool checkPoseValidity() const;
};   // 0x50
