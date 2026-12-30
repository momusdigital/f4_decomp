// bhkCharRigidBodyControllerCinfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/bhkCharacterControllerCinfo.h"

class bhkCharRigidBodyControllerCinfo : public bhkCharacterControllerCinfo
{
public:
    virtual ~bhkCharRigidBodyControllerCinfo();

    __declspec(align(8)) uint8_t RBInfo[0xa0];   // bhkCharacterRigidBodyCinfo, 0xa0
};   // 0x140
