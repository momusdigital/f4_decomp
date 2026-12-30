// Functions of bsmain/XINISetting in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include "NiExtraData.h"
#include "NiRefObject.h"

// @f4 0x141c937e0  bsmain/XINISetting.cpp:93
struct INISettingCollection
{
    uint8_t objectState[0x110];
    INISettingCollection* pHandle;

    bool INISettingCollection_Open();
};

bool INISettingCollection::INISettingCollection_Open()
{
    pHandle = this;
    return true;
}

// @f4 0x141c937f0  bsmain/XINISetting.cpp:103
// Stand-in for INISettingCollection.
struct SettingCollection {
    char pad000[0x110];
    void* handle;  // 110

    bool INISettingCollection_Close();
};

// src: RTTI - INISettingCollection, virtual function slot 6: close (forget the file handle); always succeeds.
bool SettingCollection::INISettingCollection_Close()
{
    handle = NULL;
    return true;
}

// @f4 0x141c93870  bsmain/XINISetting.cpp:149
struct Setting {
    void INISettingCollection_SubKey(char* prefix);

    uint8_t unk00[0x10];
    const char* pKey;
};

// Copies the part of the name before the first ':' (or all of it).
void Setting::INISettingCollection_SubKey(char* apSubKey) {
    if (!apSubKey) {
        return;
    }
    *apSubKey = 0;
    const char* text = pKey;
    if (text) {
        const char* colon = strchr(text, ':');
        size_t span = colon ? static_cast<size_t>(colon - text) : strlen(text);
        uint32_t length = static_cast<uint32_t>(span);
        strncpy_s(apSubKey, length + static_cast<size_t>(1), text, length);
        apSubKey[length] = 0;
    }
}
