#include "Setting.h"

// src: PC_PDB_2019 0x140d56b20
template <>
bool SettingCollection<Setting>::WriteSettingsToFile()
{
    bool ok = false;
    if (pSettingFile)
    {
        ok = Open(true);
    }
    if (ok)
    {
        ok = WriteSettings();
        Close();
    }
    return ok;
}
