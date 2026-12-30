#include "Setting.h"
#include "SCRIPT_PARAMETER.h"
#include "TESObjectREFR.h"
#include "ScriptLocals.h"

class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};

extern const char* pAppININame;
extern const char* pAppCustomININame;
extern const char* pAppPrefININame;
extern char BSUtilities_pPersonalPath[];
extern const char str_UNKNOWN[];
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

template <class Collection>
struct INISettingAccess : SettingT<Collection> {
    static Collection* GetCollection() {
        SettingT<Collection>::InitCollection();
        return SettingT<Collection>::pCollection;
    }
};

struct MemoryContext {
    uint32_t previous;
    explicit MemoryContext(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~MemoryContext() { etMemContextS = previous; }
};

template <class T>
inline bool SettingCollection<T>::ReadSettingsFromFile(const char* file) {
    MemoryContext context(99);
    if (!file)
        pSettingFile[0] = 0;
    else if (file != pSettingFile)
        strcpy_s(pSettingFile, sizeof(pSettingFile), file);
    bool success = Open(false);
    if (success) {
        ReadSettings();
        Close();
    }
    return success;
}

class Script {
public:
    static bool RefreshINIFunction(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*,
                                   Script*, ScriptLocals*, float&, unsigned&);
};

// src: PC_PDB_2019 0x14051e470
bool Script::RefreshINIFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
    float& afReturnValue, unsigned& auiOffset) {
    char piniPath[260];
    if (pAppININame) {
        strcpy_s(piniPath, sizeof(piniPath), BSUtilities_pPersonalPath);
        strcat_s(piniPath, sizeof(piniPath), pAppININame);
        INISettingAccess<INISettingCollection>::GetCollection()->ReadSettingsFromFile(piniPath);
    }
    if (pAppCustomININame) {
        strcpy_s(piniPath, sizeof(piniPath), BSUtilities_pPersonalPath);
        strcat_s(piniPath, sizeof(piniPath), pAppCustomININame);
        INISettingAccess<INISettingCollection>::GetCollection()->ReadSettingsFromFile(piniPath);
    }
    if (pAppPrefININame) {
        strcpy_s(piniPath, sizeof(piniPath), BSUtilities_pPersonalPath);
        strcat_s(piniPath, sizeof(piniPath), pAppPrefININame);
        INISettingAccess<INIPrefSettingCollection>::GetCollection()->ReadSettingsFromFile(piniPath);
    }
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("The in-game settings have been refreshed from the %s file.", pAppININame ? pAppININame : str_UNKNOWN);
    return true;
}
