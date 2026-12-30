// Setting.h: the engine's settings: Setting, SettingT<Collection>, and the collections that load and save them (game
// settings, INI, INI preferences, registry). Standards Q5: use these, do not redefine them.
// src: PC_PDB_2019 (layouts, member names, signatures; virtual function order checked against the executable's
// vftables: ??_7Setting@@6B@, ??_7?$SettingCollection@VSetting@@@@6B@, ??_7GameSettingCollection@@6B@, ...)
//
// A setting is one global definition. It produces both its initialiser and its exit-time destructor, exactly as the
// game was built:
//   SettingT<GameSettingCollection> fJumpHeightMin("fJumpHeightMin", 76.0f);
//   SettingT<INISettingCollection> bShowCompass("bShowCompass:Interface", true);
// The object, the `dynamic initializer` (??__E) and the `dynamic atexit destructor` (??__F) are named in the shared
// symbol map under the setting's real name. Submit that one line for either address.
#pragma once
#include "f4_common.h"
#include "BSSimpleList.h"

class TESFile;

// The thread's memory context. SettingT's constructor files its allocations under context 99. Its real name is not in
// the published symbols, so it keeps its placeholder.
extern __declspec(thread) uint32_t etMemContextS;

// The value of a setting; which member is used depends on the key's first letter (f float, i int, u unsigned,
// b bool, s string, c char, h unsigned char).
union SETTING_VALUE {
    const char* str;
    int i;
    unsigned int u;
    float f;
    bool b;
    char c;
    unsigned char h;
};

class Setting {
public:
    enum SETTING_TYPE : int;

    Setting(const char* key, int value) { uValue.i = value; pKey = key; }
    Setting(const char* key, unsigned int value) { uValue.u = value; pKey = key; }
    Setting(const char* key, float value) { uValue.f = value; pKey = key; }
    Setting(const char* key, bool value) { uValue.b = value; pKey = key; }
    Setting(const char* key, char value) { uValue.c = value; pKey = key; }
    Setting(const char* key, unsigned char value) { uValue.h = value; pKey = key; }
    Setting(const char* key, const char* value) { uValue.str = value; pKey = key; }

    virtual ~Setting();                              // 0x141c91ef0
    virtual bool IsPrefSetting();                    // 0x141c92250

    static SETTING_TYPE DataType(const char* key);   // 0x141c92180
    unsigned int DataSize();                         // 0x141c920e0
    float Float() const { return uValue.f; }         // kept copy 0x140008840 (10 Dec 2026, RedWatchWanderer)

    SETTING_VALUE uValue;   // +0x08
    const char* pKey;       // +0x10  "name" or "name:Section"

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const char *String() const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int &UIntR();
};

template <class T>
class SettingCollection {
public:
    virtual ~SettingCollection() {}
    virtual void Add(T* setting) = 0;
    virtual void Remove(T* setting) = 0;
    virtual bool WriteSetting(T& setting) = 0;
    virtual bool ReadSetting(T& setting) = 0;
    virtual bool Open(bool write);                   // SettingCollection<Setting>: 0x140024890
    virtual bool Close();                            // 0x140022890
    virtual bool ReadSettingsFromProfile();          // 0x140025020
protected:
    virtual bool WriteSettings();                    // 0x140026d20
    virtual bool ReadSettings();                     // 0x140024ee0
public:
    bool Open(const char* file, bool write);         // 0x14054f750
    bool ReadSettingsFromFile(const char* file);     // 0x140550400
    bool WriteSettingsToFile(const char* file);      // 0x140551a40
    bool WriteSettingsToFile();                      // 0x140d56b20

    char pSettingFile[260];   // +0x008
    void* pHandle;            // +0x110
};

template <class T>
class SettingCollectionMap : public SettingCollection<T> {
public:
    SettingCollectionMap(unsigned int mapSize);      // SettingCollectionMap<Setting>: 0x14001ef00
    virtual ~SettingCollectionMap();                 // 0x1400201a0
    virtual void Add(T* setting);                    // 0x140021ea0
    virtual void Remove(T* setting);                 // 0x140025720
protected:
    virtual bool WriteSettings();                    // 0x140026da0
    virtual bool ReadSettings();                     // 0x140024fa0
public:
    T* GetPtr(const char* key);                      // 0x140254ff0
    void Clear();                                    // 0x140d4bc00

    // BSTBTree<BSFixedString, T*, Entry, BSTObjectArenaHeapAlloc, 128, 0>; not modelled yet.
    uint8_t Settings[0x20];   // +0x118
};

template <class T>
class SettingCollectionList : public SettingCollection<T> {
public:
    virtual ~SettingCollectionList();                // SettingCollectionList<Setting>: 0x1400200d0
    virtual void Add(T* setting);                    // 0x140021d90
    virtual void Remove(T* setting);                 // 0x1400256f0
protected:
    virtual bool WriteSettings();                    // 0x140026d30
    virtual bool ReadSettings();                     // 0x140024ef0
public:
    bool Get(const char* key, T*& setting);          // 0x140516b70
    T* GetPtr(const char* key);                      // 0x140516d70

    BSSimpleList<T*> SettingsA;   // +0x118
};

class GameSettingCollection : public SettingCollectionMap<Setting> {
public:
    GameSettingCollection();                         // 0x14001f480
    virtual ~GameSettingCollection();                // 0x140020330
    virtual bool WriteSetting(Setting& setting);     // 0x140254ba0
    virtual bool ReadSetting(Setting& setting);      // 0x140254bb0
    virtual bool Open(bool write);                   // 0x140254bd0
    virtual bool Close();                            // 0x140254bf0
    virtual bool ReadSetting(TESFile* file, const char* key);   // 0x140254c10
};

class INISettingCollection : public SettingCollectionList<Setting> {
public:
    virtual ~INISettingCollection();
    virtual bool WriteSetting(Setting& setting);     // 0x141c93220
    virtual bool ReadSetting(Setting& setting);      // 0x141c93410
    virtual bool Open(bool write);                   // 0x141c937e0
    virtual bool Close();                            // 0x141c937f0

    static void MainKey(Setting& setting, char* out);   // 0x141c93810
    static void SubKey(Setting& setting, char* out);    // 0x141c93870
};

class INIPrefSettingCollection : public INISettingCollection {
public:
    virtual ~INIPrefSettingCollection();
};

class RegSettingCollection : public SettingCollectionList<Setting> {
public:
    virtual ~RegSettingCollection();
    virtual bool WriteSetting(Setting& setting);     // 0x141cf7710
    virtual bool ReadSetting(Setting& setting);      // 0x141cf7800
    virtual bool Open(bool write);                   // 0x141cf7950
    virtual bool Close();                            // 0x141cf79d0

    static unsigned int GetType(Setting& setting);   // 0x141cf7a10
};

// The body of every SettingT constructor (written out once here; undefined at the end of this header).
#define F4_SETTINGT_ADD()                                   \
    {                                                       \
        const uint32_t previousContext = etMemContextS;     \
        etMemContextS = 99;                                 \
        InitCollection();                                   \
        pCollection->Add(this);                             \
        etMemContextS = previousContext;                    \
    }

// A setting that adds itself to its collection T when constructed and removes itself when destroyed. The collection
// is created on first use (InitCollection).
template <class T>
class SettingT : public Setting {
public:
    SettingT(const char* key, int value) : Setting(key, value) F4_SETTINGT_ADD()
    SettingT(const char* key, unsigned int value) : Setting(key, value) F4_SETTINGT_ADD()
    SettingT(const char* key, float value) : Setting(key, value) F4_SETTINGT_ADD()
    SettingT(const char* key, bool value) : Setting(key, value) F4_SETTINGT_ADD()
    SettingT(const char* key, char value) : Setting(key, value) F4_SETTINGT_ADD()
    SettingT(const char* key, unsigned char value) : Setting(key, value) F4_SETTINGT_ADD()
    SettingT(const char* key, const char* value) : Setting(key, value) F4_SETTINGT_ADD()
    virtual ~SettingT() { InitCollection(); pCollection->Remove(this); }

protected:
    static void InitCollection();                    // GameSettingCollection 0x1400240b0, INI 0x140024120, ...
    static T* pCollection;
};

#undef F4_SETTINGT_ADD
