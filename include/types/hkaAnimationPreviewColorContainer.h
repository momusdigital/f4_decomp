// hkaAnimationPreviewColorContainer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkaAnimationPreviewColorContainer : public hkReferencedObject
{
public:
    virtual ~hkaAnimationPreviewColorContainer();
    void newPreviewColor(unsigned int);

    __declspec(align(8)) uint8_t m_previewColor[0x10];   // hkArray<unsigned int,hkContainerHeapAllocator>, 0x10
};   // 0x20
