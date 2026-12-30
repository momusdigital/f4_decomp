#include "f4_common.h"
#include "Setting.h"

extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(
    const char* lpAppName,
    const char* lpKeyName,
    const char* lpString,
    const char* lpFileName);

int BSsprintf(char* apBuffer, size_t auiSize, const char* apFormat, ...);

enum SettingTypeEnum : int {
    kBinary = 0,
    kChar = 1,
    kUChar = 2,
    kInt = 3,
    kUInt = 4,
    kFloat = 5,
    kString = 6,
    kRGB = 7,
    kRGBA = 8
};

// src: PC_PDB_2019 0x141c93220
bool INISettingCollection::WriteSetting(Setting& arSetting) {
    char pbuffer[1024];
    char psubKey[64];
    char pmainKey[64];
    bool bResult = false;
    if (arSetting.pKey) {
        bool bNeedsOpen = (pHandle == 0);
        if (bNeedsOpen) {
            Open(true);
        }
        if (pHandle) {
            Setting::SETTING_TYPE eType = Setting::DataType(arSetting.pKey);
            MainKey(arSetting, pmainKey);
            SubKey(arSetting, psubKey);
            switch (static_cast<int>(eType)) {
                case kString:
                    bResult = WritePrivateProfileStringA(pmainKey, psubKey, arSetting.uValue.str, pSettingFile) != 0;
                    break;
                case kChar:
                case kInt:
                    BSsprintf(pbuffer, sizeof(pbuffer), "%d", arSetting.uValue.i);
                    bResult = WritePrivateProfileStringA(pmainKey, psubKey, pbuffer, pSettingFile) != 0;
                    break;
                case kFloat:
                    BSsprintf(pbuffer, sizeof(pbuffer), "%.4f", arSetting.uValue.f);
                    bResult = WritePrivateProfileStringA(pmainKey, psubKey, pbuffer, pSettingFile) != 0;
                    break;
                case kRGB: {
                    unsigned int u = arSetting.uValue.u;
                    BSsprintf(
                        pbuffer,
                        sizeof(pbuffer),
                        "%u,%u,%u",
                        u >> 24,
                        (u >> 16) & 0xFF,
                        (u >> 8) & 0xFF);
                    bResult = WritePrivateProfileStringA(pmainKey, psubKey, pbuffer, pSettingFile) != 0;
                    break;
                }
                case kRGBA: {
                    unsigned int u = arSetting.uValue.u;
                    BSsprintf(
                        pbuffer,
                        sizeof(pbuffer),
                        "%u,%u,%u,%u",
                        u >> 24,
                        (u >> 16) & 0xFF,
                        (u >> 8) & 0xFF,
                        u & 0xFF);
                    bResult = WritePrivateProfileStringA(pmainKey, psubKey, pbuffer, pSettingFile) != 0;
                    break;
                }
                case kUChar:
                case kUInt:
                default:
                    BSsprintf(pbuffer, sizeof(pbuffer), "%u", arSetting.uValue.u);
                    bResult = WritePrivateProfileStringA(pmainKey, psubKey, pbuffer, pSettingFile) != 0;
                    break;
            }
        }
        if (bNeedsOpen) {
            Close();
        }
    }
    return bResult;
}
