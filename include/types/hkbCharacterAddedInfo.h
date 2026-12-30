// hkbCharacterAddedInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkQsTransformf.h"
#include "types/hkStringPtr.h"

class hkClass;
class hkbCharacterAddedInfo : public hkReferencedObject
{
public:
    virtual ~hkbCharacterAddedInfo();

    unsigned __int64 m_characterId;   // 0x10
    hkStringPtr m_instanceName;   // 0x18
    hkStringPtr m_templateName;   // 0x20
    hkStringPtr m_fullPathToProject;   // 0x28
    hkStringPtr m_localScriptsPath;   // 0x30
    hkStringPtr m_remoteScriptsPath;   // 0x38
    __declspec(align(8)) uint8_t m_skeleton[0x8];   // hkRefPtr<hkaSkeleton>, 0x40
    hkQsTransformf m_worldFromModel;   // 0x50
    __declspec(align(8)) uint8_t m_poseModelSpace[0x10];   // hkArray<hkQsTransformf,hkContainerHeapAllocator>, 0x80

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x90
