// hkMemoryMeshTexture: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkMeshTexture.h"
#include "types/hkStringPtr.h"

class hkMeshTexture;

class hkMemoryMeshTexture : public hkMeshTexture
{
public:
    virtual ~hkMemoryMeshTexture();
    virtual void setData(unsigned char *, int, int);
    virtual int getTextureCoordChannel() const;
    virtual void setTextureCoordChannel(int);
    virtual bool equals(const hkMeshTexture *) const;

    hkStringPtr m_filename;   // 0x10
    __declspec(align(8)) uint8_t m_data[0x10];   // hkArray<unsigned char,hkContainerHeapAllocator>, 0x18
    uint8_t m_format[0x1];   // hkEnum<enum hkMeshTexture::Format,signed char>, 0x28
    hkBool m_hasMipMaps;   // 0x29
    uint8_t m_filterMode[0x1];   // hkEnum<enum hkMeshTexture::FilterMode,signed char>, 0x2a
    uint8_t m_usageHint[0x1];   // hkEnum<enum hkMeshTexture::TextureUsageType,signed char>, 0x2b
    int m_textureCoordChannel;   // 0x2c
};   // 0x30
