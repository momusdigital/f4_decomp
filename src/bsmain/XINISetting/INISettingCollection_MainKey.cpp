#include "f4_common.h"
#include "Setting.h"
#include <string.h>

// src: PC_PDB_2019 0x141c93810
void INISettingCollection::MainKey(Setting& arSetting, char* apMainKey)
{
    const char* pMain = "MAIN";
    if (apMainKey)
    {
        if (arSetting.pKey)
        {
            const char* pColon = strchr(arSetting.pKey, ':');
            if (pColon)
                pMain = pColon + 1;
        }
        strcpy_s(apMainKey, 64, pMain);
    }
}
