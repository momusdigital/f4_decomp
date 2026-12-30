#pragma once
// The members of hkbCustomTestGeneratorSimpleTypes by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkbCustomTestGeneratorSimpleTypes
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_variableBindingSet_m_pntr;   // 0x10
    void *m_cachedBindables_m_data;   // 0x18
    int m_cachedBindables_m_size;   // 0x20
    int m_cachedBindables_m_capacityAndFlags;   // 0x24
    char m_areBindablesCached_m_bool;   // 0x28
    char m_hasEnableChanged_m_bool;   // 0x29
    char pad2a[0x6];
    unsigned __int64 m_userData;   // 0x30
    void *m_name_m_stringAndFlag;   // 0x38
    unsigned short m_id;   // 0x40
    signed char m_cloneState_m_storage;   // 0x42
    unsigned char m_type_m_storage;   // 0x43
    char pad44[0x4];
    void *m_nodeInfo;   // 0x48
    char pad50[0x24];
    short m_partitionInfo_m_numBones;   // 0x74
    short m_partitionInfo_m_numMaxPartitions;   // 0x76
    void *m_syncInfo;   // 0x78
    char pad80[0x8];
    void *m_skeleton;   // 0x88
    bool m_inheritedHiddenMember;   // 0x90
    bool m_protectedInheritedHiddenMember;   // 0x91
    bool m_privateInheritedHiddenMember;   // 0x92
    char pad93[0x5];
    __int64 m_simpleTypeHkInt64;   // 0x98
    unsigned __int64 m_simpleTypeHkUint64;   // 0xa0
    bool m_simpleHiddenTypeCopyStart;   // 0xa8
    bool m_simpleTypeBool;   // 0xa9
    char m_simpleTypeHkBool_m_bool;   // 0xaa
    char padab[0x5];
    void *m_simpleTypeCString;   // 0xb0
    void *m_simpleTypeHkStringPtr_m_stringAndFlag;   // 0xb8
    signed char m_simpleTypeHkInt8;   // 0xc0
    char padc1[0x1];
    short m_simpleTypeHkInt16;   // 0xc2
    int m_simpleTypeHkInt32;   // 0xc4
    unsigned char m_simpleTypeHkUint8;   // 0xc8
    char padc9[0x1];
    unsigned short m_simpleTypeHkUint16;   // 0xca
    unsigned int m_simpleTypeHkUint32;   // 0xcc
    float m_simpleTypeHkReal;   // 0xd0
    signed char m_simpleTypeHkInt8Default;   // 0xd4
    char padd5[0x1];
    short m_simpleTypeHkInt16Default;   // 0xd6
    int m_simpleTypeHkInt32Default;   // 0xd8
    unsigned char m_simpleTypeHkUint8Default;   // 0xdc
    char paddd[0x1];
    unsigned short m_simpleTypeHkUint16Default;   // 0xde
    unsigned int m_simpleTypeHkUint32Default;   // 0xe0
    float m_simpleTypeHkRealDefault;   // 0xe4
    signed char m_simpleTypeHkInt8Clamp;   // 0xe8
    char pade9[0x1];
    short m_simpleTypeHkInt16Clamp;   // 0xea
    int m_simpleTypeHkInt32Clamp;   // 0xec
    unsigned char m_simpleTypeHkUint8Clamp;   // 0xf0
    char padf1[0x1];
    unsigned short m_simpleTypeHkUint16Clamp;   // 0xf2
    unsigned int m_simpleTypeHkUint32Clamp;   // 0xf4
    float m_simpleTypeHkRealClamp;   // 0xf8
    bool m_simpleHiddenTypeCopyEnd;   // 0xfc
    char padfd[0x3];
};
}
