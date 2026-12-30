#include "Setting.h"

// src: PC_PDB_2019 0x140254ba0

// The writer every game setting is forwarded to.
extern bool (*GameSettingCollection_RWPolicy_pWrite)(Setting& setting);

bool GameSettingCollection::WriteSetting(Setting& arSetting)
{
    return GameSettingCollection_RWPolicy_pWrite(arSetting);
}
