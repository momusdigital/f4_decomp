#pragma once
#include "f4_common.h"
#include "shared/BGSAimModel.h"

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};
