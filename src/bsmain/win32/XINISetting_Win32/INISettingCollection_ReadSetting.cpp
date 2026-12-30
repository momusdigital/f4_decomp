#include "f4_common.h"
#include "Setting.h"
#include <stdio.h>
#include <string.h>

extern "C" __declspec(dllimport) unsigned int __stdcall GetPrivateProfileIntA(
    const char* lpAppName,
    const char* lpKeyName,
    int nDefault,
    const char* lpFileName);

extern "C" __declspec(dllimport) unsigned long __stdcall GetPrivateProfileStringA(
    const char* lpAppName,
    const char* lpKeyName,
    const char* lpDefault,
    char* lpReturnedString,
    unsigned long nSize,
    const char* lpFileName);

int BSsprintf(char* apBuffer, size_t auiSize, const char* apFormat, ...);

namespace SettingHandlerMap {
void SettingUpdated(const Setting& arSetting);
}

extern SettingT<INISettingCollection> sLanguage;
extern "C" Setting& Setting_operator_assign_char(Setting* apThis, const char* apStr);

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

// src: PC_PDB_2019 0x141c93410
bool INISettingCollection::ReadSetting(Setting& arSetting) {
    char puniBuffer[4096];
    char plangBuffer[4096];
    char pbuffer[1024];
    char sDefault[256];
    char psubKey[64];
    char pmainKey[64];
    unsigned int r;
    unsigned int g;
    unsigned int b;
    unsigned int a;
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
                    if (strcmp(pmainKey, "LANGUAGE") == 0) {
                        GetPrivateProfileStringA("General", "sLanguage", sLanguage.uValue.str, plangBuffer, 1024, pSettingFile);
                        strcpy(pmainKey, plangBuffer);
                    }
                    GetPrivateProfileStringA(pmainKey, psubKey, arSetting.uValue.str, puniBuffer, 1024, pSettingFile);
                    Setting_operator_assign_char(&arSetting, puniBuffer);
                    break;
                case kChar:
                    arSetting.uValue.c = static_cast<char>(GetPrivateProfileIntA(pmainKey, psubKey, arSetting.uValue.c, pSettingFile));
                    SettingHandlerMap::SettingUpdated(arSetting);
                    break;
                case kFloat:
                    BSsprintf(sDefault, sizeof(sDefault), "%f", arSetting.uValue.f);
                    if (GetPrivateProfileStringA(pmainKey, psubKey, sDefault, pbuffer, sizeof(pbuffer), pSettingFile)) {
                        bResult = (sscanf(pbuffer, "%f", &arSetting.uValue.f) == 1);
                        if (bResult) {
                            SettingHandlerMap::SettingUpdated(arSetting);
                        }
                    }
                    break;
                case kRGB:
                    if (GetPrivateProfileStringA(pmainKey, psubKey, "", pbuffer, sizeof(pbuffer), pSettingFile)) {
                        bResult = (sscanf(pbuffer, "%u,%u,%u", &r, &g, &b) == 3);
                        arSetting.uValue.u = ((((r << 8) | (g & 0xFF)) << 8 | (b & 0xFF)) << 8) | 0xFF;
                        SettingHandlerMap::SettingUpdated(arSetting);
                    }
                    break;
                case kRGBA:
                    if (GetPrivateProfileStringA(pmainKey, psubKey, "", pbuffer, sizeof(pbuffer), pSettingFile)) {
                        bResult = (sscanf(pbuffer, "%u,%u,%u,%u", &r, &g, &b, &a) == 4);
                        arSetting.uValue.u = ((((r << 8) | (g & 0xFF)) << 8 | (b & 0xFF)) << 8) | (a & 0xFF);
                        SettingHandlerMap::SettingUpdated(arSetting);
                    }
                    break;
                case kBinary:
                    arSetting.uValue.b = GetPrivateProfileIntA(pmainKey, psubKey, arSetting.uValue.b != 0, pSettingFile) != 0;
                    SettingHandlerMap::SettingUpdated(arSetting);
                    break;
                case kUChar:
                case kInt:
                case kUInt:
                default:
                    arSetting.uValue.i = GetPrivateProfileIntA(pmainKey, psubKey, arSetting.uValue.i, pSettingFile);
                    SettingHandlerMap::SettingUpdated(arSetting);
                    break;
            }
        }
        if (bNeedsOpen) {
            Close();
        }
    }
    return bResult;
}
