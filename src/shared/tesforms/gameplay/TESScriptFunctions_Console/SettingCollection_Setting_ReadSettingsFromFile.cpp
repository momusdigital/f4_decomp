#include "f4_common.h"
#include "Setting.h"

// Saves the thread's allocation tag while loading settings.
struct SettingsTagScope {
    int saved;
    SettingsTagScope() : saved(etMemContextS) { etMemContextS = 99; }
    ~SettingsTagScope() { etMemContextS = saved; }
};

// src: PC_PDB_2019 0x140550400
bool SettingCollection<Setting>::ReadSettingsFromFile(const char* apFileName)
{
    SettingsTagScope scope;

    if (apFileName != nullptr)
    {
        if (apFileName != pSettingFile)
            strcpy_s(pSettingFile, 0x104, apFileName);
    }
    else
    {
        pSettingFile[0] = '\0';
    }

    bool opened = Open(false);
    if (opened)
    {
        ReadSettings();
        Close();
    }

    return opened;
}
