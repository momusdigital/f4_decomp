// hkbJigglerGroup: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkbBindable.h"

class hkClass;
class hkbJigglerGroup : public hkbBindable
{
public:
    virtual ~hkbJigglerGroup();

    __declspec(align(8)) uint8_t m_boneIndices[0x8];   // hkRefPtr<hkbBoneIndexArray>, 0x30
    float m_mass;   // 0x38
    float m_stiffness;   // 0x3c
    float m_damping;   // 0x40
    float m_maxElongation;   // 0x44
    float m_maxCompression;   // 0x48
    hkBool m_propagateToChildren;   // 0x4c
    hkBool m_affectSiblings;   // 0x4d
    hkBool m_rotateBonesForSkinning;   // 0x4e
    hkBool m_pad[5];   // 0x4f

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x58
