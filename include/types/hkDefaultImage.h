// hkDefaultImage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkImage.h"

class hkDefaultImage : public hkImage
{
public:
    virtual ~hkDefaultImage();
    virtual void *accessData();

    __declspec(align(8)) uint8_t m_data[0x10];   // hkArray<unsigned char,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_descriptor[0x18];   // hkImage::Descriptor, 0x20
};   // 0x38
