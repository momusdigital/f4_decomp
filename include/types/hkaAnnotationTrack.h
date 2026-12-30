// hkaAnnotationTrack: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkStringPtr.h"

class hkaAnnotationTrack
{
public:
    hkStringPtr m_trackName;   // 0x0
    __declspec(align(8)) uint8_t m_annotations[0x10];   // hkArray<hkaAnnotationTrack::Annotation,hkContainerHeapAllocator>, 0x8
};   // 0x18
