#pragma once
// The members of hknpCompoundShape by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpCompoundShape
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    unsigned short m_flags_m_storage;   // 0x10
    unsigned char m_numShapeKeyBits;   // 0x12
    unsigned char m_dispatchType_m_storage;   // 0x13
    float m_convexRadius;   // 0x14
    unsigned __int64 m_userData;   // 0x18
    void *m_properties;   // 0x20
    char pad28[0x8];
    unsigned int m_edgeWeldingMap_m_secondaryKeyMask;   // 0x30
    unsigned int m_edgeWeldingMap_m_sencondaryKeyBits;   // 0x34
    void *m_edgeWeldingMap_m_primaryKeyToIndex_m_data;   // 0x38
    int m_edgeWeldingMap_m_primaryKeyToIndex_m_size;   // 0x40
    int m_edgeWeldingMap_m_primaryKeyToIndex_m_capacityAndFlags;   // 0x44
    void *m_edgeWeldingMap_m_valueAndSecondaryKeys_m_data;   // 0x48
    int m_edgeWeldingMap_m_valueAndSecondaryKeys_m_size;   // 0x50
    int m_edgeWeldingMap_m_valueAndSecondaryKeys_m_capacityAndFlags;   // 0x54
    unsigned int m_shapeTagCodecInfo;   // 0x58
    char pad5c[0x4];
    void *m_instances_m_elements_m_data;   // 0x60
    int m_instances_m_elements_m_size;   // 0x68
    int m_instances_m_elements_m_capacityAndFlags;   // 0x6c
    int m_instances_m_firstFree;   // 0x70
    char pad74[0x2c];
    char m_isMutable_m_bool;   // 0xa0
    char pada1[0x7];
    unsigned __int64 m_mutationSignals_m_shapeMutated_m_slots_m_ptrAndInt;   // 0xa8
    unsigned __int64 m_mutationSignals_m_shapeDestroyed_m_slots_m_ptrAndInt;   // 0xb0
    char padb8[0x8];
};
}
