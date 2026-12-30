// hkbCharacterStringData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkStringPtr.h"

class hkClass;
class hkbCharacterStringData : public hkReferencedObject
{
public:
    virtual ~hkbCharacterStringData();

    __declspec(align(8)) uint8_t m_skinNames[0x10];   // hkArray<hkbCharacterStringData::FileNameMeshNamePair,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_boneAttachmentNames[0x10];   // hkArray<hkbCharacterStringData::FileNameMeshNamePair,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_animationBundleNameData[0x10];   // hkArray<hkbAssetBundleStringData,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_animationBundleFilenameData[0x10];   // hkArray<hkbAssetBundleStringData,hkContainerHeapAllocator>, 0x40
    __declspec(align(8)) uint8_t m_characterPropertyNames[0x10];   // hkArray<hkStringPtr,hkContainerHeapAllocator>, 0x50
    __declspec(align(8)) uint8_t m_retargetingSkeletonMapperFilenames[0x10];   // hkArray<hkStringPtr,hkContainerHeapAllocator>, 0x60
    __declspec(align(8)) uint8_t m_lodNames[0x10];   // hkArray<hkStringPtr,hkContainerHeapAllocator>, 0x70
    __declspec(align(8)) uint8_t m_mirroredSyncPointSubstringsA[0x10];   // hkArray<hkStringPtr,hkContainerHeapAllocator>, 0x80
    __declspec(align(8)) uint8_t m_mirroredSyncPointSubstringsB[0x10];   // hkArray<hkStringPtr,hkContainerHeapAllocator>, 0x90
    hkStringPtr m_name;   // 0xa0
    hkStringPtr m_rigName;   // 0xa8
    hkStringPtr m_ragdollName;   // 0xb0
    hkStringPtr m_behaviorFilename;   // 0xb8
    hkStringPtr m_luaScriptOnCharacterActivated;   // 0xc0
    hkStringPtr m_luaScriptOnCharacterDeactivated;   // 0xc8
    __declspec(align(8)) uint8_t m_luaFiles[0x10];   // hkArray<hkStringPtr,hkContainerHeapAllocator>, 0xd0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0xe0
