// Functions of Havok/common/geometryutilities/mesh/memory/hkMemoryMeshTexture in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f5d460  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshTexture.cpp:20
namespace ns_hkMemoryMeshTexture_ctor {
// src: PC_PDB_2019 0x141f5d460 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkMeshTexture
{
public:
    hkMeshTexture() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkMeshTexture();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};


struct hkArray_unsigned_char_hkContainerHeapAllocator
{
    hkArray_unsigned_char_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkEnum_enum_hkMeshTexture_Format_signed_char
{
    hkEnum_enum_hkMeshTexture_Format_signed_char() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool
{
    hkBool() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkEnum_enum_hkMeshTexture_FilterMode_signed_char
{
    hkEnum_enum_hkMeshTexture_FilterMode_signed_char() : unk00((uint8_t)0x2) {}

    uint8_t unk00;   // 00
};

struct hkEnum_enum_hkMeshTexture_TextureUsageType_signe_e0b6
{
    hkEnum_enum_hkMeshTexture_TextureUsageType_signe_e0b6() : unk00(0) {}

    uint8_t unk00;   // 00
};

class hkMemoryMeshTexture : public hkMeshTexture
{
public:
    hkMemoryMeshTexture();

    hkStringPtr m_filename;   // 10
    hkArray_unsigned_char_hkContainerHeapAllocator m_data;   // 18 hkArray<unsigned char,hkContainerHeapAllocator>
    hkEnum_enum_hkMeshTexture_Format_signed_char m_format;   // 28 hkEnum<enum hkMeshTexture::Format,signed char>
    hkBool m_hasMipMaps;   // 29 hkBool
    hkEnum_enum_hkMeshTexture_FilterMode_signed_char m_filterMode;   // 2A hkEnum<enum hkMeshTexture::FilterMode,signed char>
    hkEnum_enum_hkMeshTexture_TextureUsageType_signe_e0b6 m_usageHint;   // 2B hkEnum<enum hkMeshTexture::TextureUsageType,signed char>
    int m_textureCoordChannel;   // 2C
};

hkMemoryMeshTexture::hkMemoryMeshTexture()
    : m_filename(), m_data(), m_format(), m_hasMipMaps(), m_filterMode(), m_usageHint(), m_textureCoordChannel((int)0xffffffff)
{
}
}   // namespace ns_hkMemoryMeshTexture_ctor
