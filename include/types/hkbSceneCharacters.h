// hkbSceneCharacters: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkbSceneCharacters
{
public:
    __declspec(align(8)) uint8_t m_characterOutputs[0x10];   // hkPointerMap<hkbCharacter *,hkbGeneratorOutput *,hkContainerHeapAllocator>, 0x0
    __declspec(align(8)) uint8_t m_characterInfos[0x10];   // hkArray<hkbSceneCharacters::SceneCharacterInfo *,hkContainerHeapAllocator>, 0x10
    bool m_isPhysicsUpdated;   // 0x20
};   // 0x28
