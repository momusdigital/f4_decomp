// hkbCharacterControllerSetup: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbRigidBodySetup.h"

struct hkbCharacterControllerSetup
{
public:
    hkbRigidBodySetup m_rigidBodySetup;   // 0x0
    __declspec(align(8)) uint8_t m_controllerCinfo[0x8];   // hkRefPtr<hkReferencedObject>, 0x20
};   // 0x28
