#pragma once
// The members of hclSkinOperator by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hclSkinOperator
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_name_m_stringAndFlag;   // 0x10
    unsigned int m_type_m_storage;   // 0x18
    char pad1c[0x4];
    void *m_boneInfluences_m_data;   // 0x20
    int m_boneInfluences_m_size;   // 0x28
    int m_boneInfluences_m_capacityAndFlags;   // 0x2c
    void *m_boneInfluenceStartPerVertex_m_data;   // 0x30
    int m_boneInfluenceStartPerVertex_m_size;   // 0x38
    int m_boneInfluenceStartPerVertex_m_capacityAndFlags;   // 0x3c
    void *m_boneFromSkinMeshTransforms_m_data;   // 0x40
    int m_boneFromSkinMeshTransforms_m_size;   // 0x48
    int m_boneFromSkinMeshTransforms_m_capacityAndFlags;   // 0x4c
    void *m_usedBoneGroupIds_m_data;   // 0x50
    int m_usedBoneGroupIds_m_size;   // 0x58
    int m_usedBoneGroupIds_m_capacityAndFlags;   // 0x5c
    char m_skinPositions_m_bool;   // 0x60
    char m_skinNormals_m_bool;   // 0x61
    char m_skinTangents_m_bool;   // 0x62
    char m_skinBiTangents_m_bool;   // 0x63
    unsigned int m_inputBufferIndex;   // 0x64
    unsigned int m_outputBufferIndex;   // 0x68
    unsigned int m_transformSetIndex;   // 0x6c
    unsigned short m_startVertex;   // 0x70
    unsigned short m_endVertex;   // 0x72
    char m_partialSkinning_m_bool;   // 0x74
    char m_dualQuaternionSkinning_m_bool;   // 0x75
    unsigned char m_boneGroupSize;   // 0x76
    char pad77[0x1];
};
}
