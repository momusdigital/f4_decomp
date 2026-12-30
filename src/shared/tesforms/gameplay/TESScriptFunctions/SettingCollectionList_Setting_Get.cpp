#include "Setting.h"

// SettingCollectionList<Setting>::Get
// src: PC_PDB_2019 0x140516b70
template <class T>
bool SettingCollectionList<T>::Get(const char* apID, T*& arpGS)
{
    if (!apID)
        return false;

    for (BSSimpleList<T*>* iter = &SettingsA; iter != NULL; iter = iter->m_pkNext)
    {
        if (!iter->m_pkNext && !iter->m_item)
            break;

        T* setting = iter->m_item;
        if (!_stricmp(setting->pKey, apID))
        {
            arpGS = setting;
            return true;
        }
    }

    return false;
}

template bool SettingCollectionList<Setting>::Get(const char* apID, Setting*& arpGS);
