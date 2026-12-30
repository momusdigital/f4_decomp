// hkaSkeletonMapperData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkQsTransformf.h"

class hkaSkeletonMapperData
{
public:
    __declspec(align(8)) uint8_t m_skeletonA[0x8];   // hkRefPtr<hkaSkeleton const >, 0x0
    __declspec(align(8)) uint8_t m_skeletonB[0x8];   // hkRefPtr<hkaSkeleton const >, 0x8
    __declspec(align(8)) uint8_t m_partitionMap[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_simpleMappingPartitionRanges[0x10];   // hkArray<hkaSkeletonMapperData::PartitionMappingRange,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_chainMappingPartitionRanges[0x10];   // hkArray<hkaSkeletonMapperData::PartitionMappingRange,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_simpleMappings[0x10];   // hkArray<hkaSkeletonMapperData::SimpleMapping,hkContainerHeapAllocator>, 0x40
    __declspec(align(8)) uint8_t m_chainMappings[0x10];   // hkArray<hkaSkeletonMapperData::ChainMapping,hkContainerHeapAllocator>, 0x50
    __declspec(align(8)) uint8_t m_unmappedBones[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0x60
    hkQsTransformf m_extractedMotionMapping;   // 0x70
    hkBool m_keepUnmappedLocal;   // 0xa0
    __declspec(align(4)) uint8_t m_mappingType[0x4];   // hkEnum<enum hkaSkeletonMapperData::MappingType,int>, 0xa4
};   // 0xb0
