// hkbCharacterData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkVector4f.h"
#include "types/hkbCharacterControllerSetup.h"

class hkReferencedObject;
class hkaBoneAttachment;
class hkbCharacterStringData;
class hkbMirroredSkeletonInfo;

class hkbCharacterData : public hkReferencedObject
{
public:
    virtual ~hkbCharacterData();
    void setStringData(hkbCharacterStringData *);
    void setMirroredSkeletonInfo(hkbMirroredSkeletonInfo *);
    int addCharacterPropertyObject(const char *, hkReferencedObject *);
    void getBoneAttachment(int, hkaBoneAttachment &) const;
    int getNumBoneAttachments() const;

    hkbCharacterControllerSetup m_characterControllerSetup;   // 0x10
    hkVector4f m_modelUpMS;   // 0x40
    hkVector4f m_modelForwardMS;   // 0x50
    hkVector4f m_modelRightMS;   // 0x60
    __declspec(align(8)) uint8_t m_characterPropertyInfos[0x10];   // hkArray<hkbVariableInfo,hkContainerHeapAllocator>, 0x70
    __declspec(align(8)) uint8_t m_numBonesPerLod[0x10];   // hkArray<int,hkContainerHeapAllocator>, 0x80
    __declspec(align(8)) uint8_t m_characterPropertyValues[0x8];   // hkRefPtr<hkbVariableValueSet>, 0x90
    __declspec(align(8)) uint8_t m_footIkDriverInfo[0x8];   // hkRefPtr<hkbFootIkDriverInfo>, 0x98
    __declspec(align(8)) uint8_t m_handIkDriverInfo[0x8];   // hkRefPtr<hkbHandIkDriverInfo>, 0xa0
    __declspec(align(8)) uint8_t m_aiControlDriverInfo[0x8];   // hkRefPtr<hkReferencedObject>, 0xa8
    __declspec(align(8)) uint8_t m_stringData[0x8];   // hkRefPtr<hkbCharacterStringData>, 0xb0
    __declspec(align(8)) uint8_t m_mirroredSkeletonInfo[0x8];   // hkRefPtr<hkbMirroredSkeletonInfo>, 0xb8
    __declspec(align(8)) uint8_t m_boneAttachmentBoneIndices[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0xc0
    __declspec(align(8)) uint8_t m_boneAttachmentTransforms[0x10];   // hkArray<hkMatrix4f,hkContainerHeapAllocator>, 0xd0
    float m_scale;   // 0xe0
    short m_numHands;   // 0xe4
    short m_numFloatSlots;   // 0xe6
};   // 0xf0
