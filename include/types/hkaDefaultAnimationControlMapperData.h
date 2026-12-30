// hkaDefaultAnimationControlMapperData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkaSkeletonMapper;

class hkaDefaultAnimationControlMapperData : public hkReferencedObject
{
public:
    virtual ~hkaDefaultAnimationControlMapperData();

    const hkaSkeletonMapper *m_mapper;   // 0x10
    __declspec(align(8)) uint8_t m_srcBoneToTrackIndices[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0x18
    __declspec(align(8)) uint8_t m_dstBoneToTrackIndices[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0x28
    __declspec(align(8)) uint8_t m_dstTrackToBoneIndices[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0x38
};   // 0x48
