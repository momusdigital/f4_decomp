#pragma once
// The members of hknpProjectileGun by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpProjectileGun
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    unsigned char m_type_m_storage;   // 0x10
    char pad11[0x7];
    void *m_name_m_stringAndFlag;   // 0x18
    unsigned char m_keyboardKey_m_storage;   // 0x20
    char pad21[0x7];
    void *m_listeners_m_data;   // 0x28
    int m_listeners_m_size;   // 0x30
    int m_listeners_m_capacityAndFlags;   // 0x34
    unsigned int m_collisionFilterInfo;   // 0x38
    char pad3c[0x4];
    int m_maxProjectiles;   // 0x40
    float m_reloadTime;   // 0x44
    float m_reload;   // 0x48
    char pad4c[0x4];
    void *m_projectiles_m_data;   // 0x50
    int m_projectiles_m_size;   // 0x58
    int m_projectiles_m_capacityAndFlags;   // 0x5c
    void *m_npWorld;   // 0x60
};
}
