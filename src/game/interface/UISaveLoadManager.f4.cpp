// Functions of game/interface/UISaveLoadManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include <string.h>
#include <stdlib.h>
#include "BSFixedString.h"
#include "NiPointer.h"
#include "types/BGSSaveLoadFileEntry.h"
#include "enums/BSContainer.h"

// @f4 0x1412bc300  game/interface/UISaveLoadManager.cpp:248
namespace ns_UISaveLoadManager_StartSaveLoadListLoading {
namespace Scaleform {
    typedef size_t UPInt;

    namespace GFx {
        class Movie;

        // src: PC_PDB_2019 (class layout and member names)
        class Value {
        public:
            enum ValueType {
                VT_Undefined = 0x00,
                VT_Boolean = 0x02,
                VT_Array = 0x09,
                VT_DisplayObject = 0x0a,
                VTC_ManagedBit = 0x40,
                VTC_TypeMask = 0x8f
            };

            // src: PC_PDB_2019 (class and member names)
            class ObjectInterface {
            public:
                bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, UPInt nargs, bool isdobj);
                void ObjectRelease(Value* val, void* pobj);
                bool PushBack(void* pdata, const Value& value);
                bool RemoveElements(void* pdata, unsigned idx, int count);
            };

            Value() : pObjectInterface(nullptr), Type(VT_Undefined) {}
            Value(bool v) : pObjectInterface(nullptr), Type(VT_Boolean) { mValue.BValue = v; }
            ~Value()
            {
                if (IsManagedValue()) {
                    pObjectInterface->ObjectRelease(this, mValue.pData);
                }
            }

            ValueType GetType() const { return static_cast<ValueType>(Type & VTC_TypeMask); }
            bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
            bool IsArray() const { return GetType() == VT_Array; }
            bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

            bool Invoke(const char* name, Value* presult, const Value* pargs, UPInt nargs)
            {
                return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
            }
            bool PushBack(const Value& val) { return pObjectInterface->PushBack(mValue.pData, val); }
            bool ClearElements() { return pObjectInterface->RemoveElements(mValue.pData, 0, -1); }

            ObjectInterface* pObjectInterface;
            unsigned int Type;
            union {
                bool BValue;
                void* pData;
            } mValue;
            UPInt DataAux;
        };
    }
}

// Scaleform::GFx::Movie::CreateObject (bound in the shared symbol map)
void Scaleform_GFx_Movie_CreateObject(Scaleform::GFx::Movie* apMovie, Scaleform::GFx::Value* pval, const char* className, const Scaleform::GFx::Value* pargs,
                   unsigned nargs);

// src: PC_PDB_2019 (class and member names).  Reasoned fields.
class BGSSaveLoadManager {
public:
    void BuildSaveGameList(unsigned __int64 auiPlayerID);
    void DeleteSaveGameList();
    void ChangeDisplayPlayerID(unsigned __int64 auiPlayerID);

    uint8_t unk00[0x18];
    unsigned int uiNumSaveGames;
    uint8_t unk1C[0x20 - 0x1c];
    bool bSaveGameListBuilt;
    uint8_t unk21[0x30 - 0x21];
    unsigned __int64 uiSaveGameListPlayerID;
    uint8_t unk38[0xd8 - 0x38];
    unsigned __int64 uiDisplayPlayerID;
};

extern BGSSaveLoadManager* pSaveLoadManager;   // the BGSSaveLoadManager singleton

// src: PC_PDB_2019 (class layout)
class UISaveLoadManager {
public:
    virtual ~UISaveLoadManager();

    unsigned __int64 GetContinueCharacter() const;
    void StartSaveLoadListLoading(Scaleform::GFx::Movie* apMovie, Scaleform::GFx::Value& arPanelObj, bool aSetRecentCharacter);

    uint8_t unk08[0x10 - 0x08];
    uint8_t ScreenshotTexture[0x18];
    Scaleform::GFx::Value SaveLoadEntryList;
    unsigned int uiCurrIndex;
    unsigned __int64 uiLastBatchUpdateTime;
    unsigned char byBatchSize;
    bool bLoadingSaves;
    bool bPlayWithoutSaving;
    bool bSaveLoadEntryListInitialized;
};

// src: PC_PDB_2019 0x1412bc300
void UISaveLoadManager::StartSaveLoadListLoading(Scaleform::GFx::Movie* apMovie, Scaleform::GFx::Value& arPanelObj, bool aSetRecentCharacter)
{
    if (apMovie && !bSaveLoadEntryListInitialized && SaveLoadEntryList.IsArray() && byBatchSize > 0) {
        if (aSetRecentCharacter) {
            const unsigned __int64 uiPlayerID = GetContinueCharacter();
            if (uiPlayerID) {
                pSaveLoadManager->DeleteSaveGameList();
                pSaveLoadManager->ChangeDisplayPlayerID(uiPlayerID);
            }
        }
        BGSSaveLoadManager* pManager = pSaveLoadManager;
        if (!pManager->bSaveGameListBuilt || pManager->uiSaveGameListPlayerID != pManager->uiDisplayPlayerID) {
            pManager->BuildSaveGameList(pManager->uiDisplayPlayerID);
        }

        // One placeholder entry per save; the batches fill them in.
        SaveLoadEntryList.ClearElements();
        for (unsigned int ui = 0; ui < pSaveLoadManager->uiNumSaveGames; ++ui) {
            Scaleform::GFx::Value newObj;
            Scaleform_GFx_Movie_CreateObject(apMovie, &newObj, nullptr, nullptr, 0);
            SaveLoadEntryList.PushBack(newObj);
        }
        bLoadingSaves = true;
        bSaveLoadEntryListInitialized = true;
    } else {
        Scaleform::GFx::Value doInitialUpdate(true);
        arPanelObj.Invoke("onSaveLoadBatchComplete", nullptr, &doInitialUpdate, 1);
    }
}
}   // namespace ns_UISaveLoadManager_StartSaveLoadListLoading

// @f4 0x1412bc4d0  game/interface/UISaveLoadManager.cpp:292
namespace ns_UISaveLoadManager_UpdateSaveLoadListLoading {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

namespace Scaleform {
namespace GFx {

class Value
{
public:
    enum ValueTypeControl
    {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask   = VTC_ConvertBit | 0x0F
    };
    enum ValueType
    {
        VT_Undefined     = 0x00,
        VT_Null          = 0x01,
        VT_Boolean       = 0x02,
        VT_Int           = 0x03,
        VT_UInt          = 0x04,
        VT_Number        = 0x05,
        VT_String        = 0x06,
        VT_StringW       = 0x07,
        VT_Object        = 0x08,
        VT_Array         = 0x09,
        VT_DisplayObject = 0x0a,
        VT_Closure       = 0x0b
    };
    union ValueUnion
    {
        int         IValue;
        unsigned    UIValue;
        double      NValue;
        bool        BValue;
        const char* pString;
        void*       pData;
    };

    class ObjectInterface
    {
    public:
        bool GetElement(void* pdata, unsigned idx, Value* pval) const;
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    ~Value() { if (IsManagedValue()) ReleaseManagedValue(); }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsUndefined() const { return GetType() == VT_Undefined; }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    void ChangeType(ValueType t) { if (IsManagedValue()) ReleaseManagedValue(); Type = t; }
    void SetBoolean(bool v) { ChangeType(VT_Boolean); mValue.BValue = v; }
    bool IsManagedValue() const { return (((unsigned)Type >> 6) & 1) != 0; }
    void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); pObjectInterface = 0; }

    bool GetElement(unsigned idx, Value* pval) const { return pObjectInterface->GetElement(mValue.pData, idx, pval); }
    bool SetMember(const char* name, const Value& val) { return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject()); }
    bool GetMember(const char* name, Value* pval) const { return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject()); }
    bool Invoke(const char* name, Value* presult, const Value* pargs, unsigned __int64 nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }
    bool Invoke(const char* name, const Value* pargs, unsigned __int64 nargs) { return Invoke(name, 0, pargs, nargs); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};

class Movie;

} // namespace GFx
} // namespace Scaleform

struct BGSSaveLoadFileEntry
{
    bool GetNeedsSync() const;
    char pad00[0x64];
    bool bLoaded64;
};

struct BGSSaveLoadManager
{
    void* vtable;
    BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator> SaveGameList;
};
extern BGSSaveLoadManager* pSaveLoadManager;
extern SettingT<INISettingCollection> uUISaveBatchLoadInterval;

void SetLocationName(Scaleform::GFx::Value& arObj, BGSSaveLoadFileEntry* apEntry);
void SetPlayTime(Scaleform::GFx::Value& arObj, BGSSaveLoadFileEntry* apEntry);

class UISaveLoadManager
{
public:
    virtual ~UISaveLoadManager();
    void UpdateSaveLoadListLoading(Scaleform::GFx::Movie&, Scaleform::GFx::Value& arPanelObj, bool abDoSaveEntryCheck);

    char pad08[0x20];
    Scaleform::GFx::Value SaveLoadEntryList;
    unsigned int uiCurrIndex;
    unsigned __int64 uiLastBatchUpdateTime;
    unsigned char byBatchSize;
    bool bLoadingSaves;
    bool bPlayWithoutSaving;
    bool bSaveLoadEntryListInitialized;
};

// src: PC_PDB_2019 0x1412bc4d0
void UISaveLoadManager::UpdateSaveLoadListLoading(Scaleform::GFx::Movie&, Scaleform::GFx::Value& arPanelObj, bool abDoSaveEntryCheck)
{
    if (!bLoadingSaves)
        return;
    if (uiLastBatchUpdateTime != 0)
    {
        unsigned __int64 uiNow = GetTickCount64();
        if (uiNow - uiLastBatchUpdateTime <= uUISaveBatchLoadInterval.uValue.u)
            return;
    }

    for (unsigned char i = 0; uiCurrIndex < pSaveLoadManager->SaveGameList.size && i < byBatchSize; ++i)
    {
        Scaleform::GFx::Value currObj;
        int iIndex = (int)uiCurrIndex;
        BGSSaveLoadFileEntry* pEntry = 0;
        if (iIndex >= 0 && iIndex < (int)pSaveLoadManager->SaveGameList.size)
            pEntry = ((BGSSaveLoadFileEntry**)pSaveLoadManager->SaveGameList.data)[pSaveLoadManager->SaveGameList.size - iIndex - 1];
        if (pEntry && SaveLoadEntryList.GetElement(uiCurrIndex, &currObj))
        {
            SetLocationName(currObj, pEntry);
            currObj.SetMember("loaded", Scaleform::GFx::Value(pEntry->bLoaded64 || !pEntry->GetNeedsSync()));
            SetPlayTime(currObj, pEntry);
        }
        ++uiCurrIndex;
    }

    if (pSaveLoadManager->SaveGameList.size == 0)
    {
        uiCurrIndex = 0;
        uiLastBatchUpdateTime = 0;
    }
    if (uiCurrIndex == pSaveLoadManager->SaveGameList.size)
        bLoadingSaves = false;

    if (abDoSaveEntryCheck && uiLastBatchUpdateTime == 0)
    {
        Scaleform::GFx::Value isSaving;
        if (!arPanelObj.IsUndefined())
            arPanelObj.GetMember("isSaving", &isSaving);
        if (isSaving.IsBool() && isSaving.GetBool())
            ++uiCurrIndex;
    }

    Scaleform::GFx::Value doInitialUpdate;
    doInitialUpdate.SetBoolean(uiLastBatchUpdateTime == 0);
    arPanelObj.Invoke("onSaveLoadBatchComplete", &doInitialUpdate, 1);
    uiLastBatchUpdateTime = GetTickCount64();
}
}   // namespace ns_UISaveLoadManager_UpdateSaveLoadListLoading

// @f4 0x1412bccb0  game/interface/UISaveLoadManager.cpp:470
namespace ns_UISaveLoadManager_PrepSaveGameScreenshot {
// src: PC_PDB_2019 0x1412bccb0 (function name, parameters and locals)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types)

namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (class Movie)
        class Movie
        {
        };

        // src: PDB 1.10.155 (class Value: the script value; the destructor releases an object value)
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                virtual ~ObjectInterface();

                bool SetMember(void*, const char*, const Value&, bool);
                void ObjectRelease(Value*, void*);
            };

            enum ValueTypeControl
            {
                VTC_ConvertBit = 0x80,
                VTC_ManagedBit = 0x40,
                VTC_OrphanedBit = 0x20,
                VTC_TypeMask = 0x8f
            };

            enum ValueType
            {
                VT_Undefined = 0,
                VT_Null = 1,
                VT_Boolean = 2,
                VT_UInt = 4,
                VT_Number = 5,
                VT_String = 6,
                VT_DisplayObject = 10
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(unsigned long auiValue) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = auiValue; }
            Value(double adValue) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = adValue; }
            Value(bool abValue) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = abValue; }
            Value(const char* apString) : pObjectInterface(0), Type(VT_String) { mValue.pString = apString; }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = VT_Undefined;
            }

            ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            bool IsNull() const { return GetType() == VT_Null; }
            bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }

        protected:
            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }

        public:
            ObjectInterface* pObjectInterface;
            ValueType Type;
            union ValueUnion
            {
                unsigned long UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                void* pData;
            } mValue;
            unsigned __int64 DataAux;
        };
    }
}

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base, and its GetAt)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    const T& GetAt(unsigned int auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 0x140cdab70 (enum UI_SCREENSHOT_TYPE); src: PDB 1.10.155 (its enumerators)
enum UI_SCREENSHOT_TYPE
{
    UIST_SCENE = 0,
    UIS_COUNT = 1
};

// src: PC_PDB_2019 0x140cdaaa0 (enum BSGraphics::Usage); src: PDB 1.10.155 (its enumerators)
namespace BSGraphics
{
    enum Usage
    {
        USAGE_DEFAULT = 0,
        USAGE_IMMUTABLE = 1,
        USAGE_DYNAMIC = 2,
        USAGE_STAGING = 3
    };
}

// src: PC_PDB_2019 0x140cdaaa0 (class NiTexture)
class NiTexture : public NiRefObject
{
};


// src: PC_PDB_2019 0x140cdaa90 (class BGSSaveLoadFileEntry and the members the function calls); src: PDB 1.10.155 (the
// members it reads, QVersion, GetPlayerLevelProgress and IsLoaded)
class BGSSaveLoadFileEntry
{
public:
    const char* GetPlayerName();                         // 0x140cdaa00
    unsigned int GetPlayerLevel();                       // 0x140cdaa30
    void GetPlayerLevelProgress(float& arProgress, float& arThreshold)
    {
        LoadData();
        arProgress = fLevelProgress;
        arThreshold = fLevelThreshold;
    }
    unsigned int GetScreenshotHeight(UI_SCREENSHOT_TYPE);   // 0x140cdab70
    bool GetNeedsSync() const;                           // 0x140cdaa90
    void GetScreenshot(UI_SCREENSHOT_TYPE, NiPointer<NiTexture>&, BSGraphics::Usage);   // 0x140cdaaa0
    int QVersion() const { return iVersion; }
    bool IsCorrupt();                                    // 0x140cdad50
    bool IsLoaded() { return bLoaded; }

protected:
    void LoadData();                                     // 0x140cdad80

public:
    unsigned char unknown00[0x30];
    int iVersion;             // +0x30
    unsigned char unknown34[0x8];
    float fLevelProgress;     // +0x3c
    float fLevelThreshold;    // +0x40
    unsigned char unknown44[0x20];
    bool bLoaded;             // +0x64
};

// src: PC_PDB_2019 0x142114450 (class BSScaleformExternalTexture and SetTexture); src: PDB 1.10.155 (its size)
class BSScaleformExternalTexture
{
public:
    bool SetTexture(NiTexture*);   // 0x142114450

    unsigned char unknown00[0x18];
};

// BGSSaveLoadHeader::LAST_COMPATIBLE_MAJOR_VERSION (src: PDB 1.10.155): the oldest save version the game still reads
// without the obsolete mark; the shared map has no name at this address.
extern const int BGSSaveLoadHeader_LAST_COMPATIBLE_MAJOR_VERSION;

// src: PC_PDB_2019 0x140cef370 (class BGSSaveLoadManager); src: PDB 1.10.155 (SaveGameListA)
class BGSSaveLoadManager
{
public:
    unsigned char unknown00[0x8];
    BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator> SaveGameListA;   // +0x08
};

// pSaveLoadManager (src: PDB 1.10.155): the save-load manager; the shared map has no name at this address.
extern BGSSaveLoadManager* pSaveLoadManager;

// `anonymous namespace'::SetLocationName (src: PDB 1.10.155): file-static in the original, which the shared map does
// not name; declared under its placeholder with external linkage.
void SetLocationName(Scaleform::GFx::Value&, BGSSaveLoadFileEntry*);

// `anonymous namespace'::SetPlayTime (src: PDB 1.10.155): file-static in the original, which the shared map does not
// name; declared under its placeholder with external linkage.
void SetPlayTime(Scaleform::GFx::Value&, BGSSaveLoadFileEntry*);

// `anonymous namespace'::GetSaveGame and its parameter (src: PDB 1.10.155): file-static in the original, defined beside
// this function, which the compiler inlines here. The index counts from the end of the manager's list.
static BGSSaveLoadFileEntry* GetSaveGame(int aiSaveIndex)
{
    if (aiSaveIndex >= 0 && aiSaveIndex < static_cast<int>(pSaveLoadManager->SaveGameListA.size))
        return pSaveLoadManager->SaveGameListA.GetAt(pSaveLoadManager->SaveGameListA.size - aiSaveIndex - 1);
    return 0;
}

// src: PC_PDB_2019 0x1412bccb0 (class UISaveLoadManager); src: PDB 1.10.155 (members and layout)
class UISaveLoadManager
{
public:
    virtual ~UISaveLoadManager();

    bool PrepSaveGameScreenshot(int aiSaveIndex, Scaleform::GFx::Value& arSaveEntry, UI_SCREENSHOT_TYPE aShotType);

    unsigned char unknown08[0x8];
    BSScaleformExternalTexture ScreenshotTexture[UIS_COUNT];   // +0x10
    Scaleform::GFx::Value SaveLoadEntryList;                   // +0x28
    unsigned int uiCurrIndex;                                  // +0x48
    unsigned __int64 uiLastBatchUpdateTime;                    // +0x50
    unsigned char byBatchSize;                                 // +0x58
    bool bLoadingSaves;                                        // +0x59
    bool bPlayWithoutSaving;                                   // +0x5a
    bool bSaveLoadEntryListInitialized;                        // +0x5b
};

// src: PC_PDB_2019 0x1412bccb0
bool UISaveLoadManager::PrepSaveGameScreenshot(int aiSaveIndex, Scaleform::GFx::Value& arSaveEntry, UI_SCREENSHOT_TYPE aShotType)
{
    BGSSaveLoadFileEntry* pEntry = GetSaveGame(aiSaveIndex);
    bool bPrepared = false;
    if (pEntry && !arSaveEntry.IsNull())
    {
        NiPointer<NiTexture> spscreenShot;
        if (pEntry->GetScreenshotHeight(aShotType) != 0)
            pEntry->GetScreenshot(aShotType, spscreenShot, BSGraphics::USAGE_DEFAULT);
        ScreenshotTexture[static_cast<unsigned int>(aShotType)].SetTexture(spscreenShot);

        arSaveEntry.SetMember("corrupt", pEntry->IsCorrupt() || pEntry->GetNeedsSync());
        arSaveEntry.SetMember("obsolete", pEntry->QVersion() < BGSSaveLoadHeader_LAST_COMPATIBLE_MAJOR_VERSION && !pEntry->GetNeedsSync());
        arSaveEntry.SetMember("name", pEntry->GetPlayerName());
        arSaveEntry.SetMember("level", static_cast<unsigned long>(pEntry->GetPlayerLevel()));

        float fProgress;
        float fThreshold;
        pEntry->GetPlayerLevelProgress(fProgress, fThreshold);
        arSaveEntry.SetMember("progress", fProgress / fThreshold);
        arSaveEntry.SetMember("loaded", pEntry->IsLoaded() || !pEntry->GetNeedsSync());

        SetLocationName(arSaveEntry, pEntry);
        SetPlayTime(arSaveEntry, pEntry);
        bPrepared = true;
    }
    return bPrepared;
}
}   // namespace ns_UISaveLoadManager_PrepSaveGameScreenshot

// @f4 0x1412bd280  game/interface/UISaveLoadManager.cpp:93
namespace ns_SetPlayTime {
namespace Scaleform {
namespace GFx {

class Value
{
public:
    enum ValueType {
        VT_Undefined = 0, VT_String = 6, VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40, VTC_TypeMask = 0x8f
    };
    class ObjectInterface
    {
    public:
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value(const char* ps) : pObjectInterface(0), Type(VT_String) { mValue.pString = ps; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }
    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

private:
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    union ValueUnion {
        const char* pString;
        void* pData;
    };
    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};

}
}


int BSsprintf(char* buffer, unsigned __int64 size, const char* format, ...);

extern SettingT<GameSettingCollection> sMenuDispalyDayAbbreviation;
extern SettingT<GameSettingCollection> sMenuDispalyHourAbbreviation;
extern SettingT<GameSettingCollection> sMenuDispalyMinuteAbbreviation;
extern SettingT<GameSettingCollection> sMenuDispalyDays;
extern SettingT<GameSettingCollection> sMenuDispalyHours;
extern SettingT<GameSettingCollection> sMenuDispalyMinutes;

inline const char* GetStr(Setting& s) { return s.uValue.str; }
inline unsigned __int64 Parse(const char* s, char** e, int b) { return _strtoui64(s, e, b); }
namespace
{

// src: PC_PDB_2019 0x1412bd280
void SetPlayTime(Scaleform::GFx::Value& arPanelObj, BGSSaveLoadFileEntry* apEntry)
{
    const char* pPlayTime = apEntry->GetPlayTime();
    if (pPlayTime == 0 || *pPlayTime == 0)
    {
        Scaleform::GFx::Value playTime("");
        arPanelObj.SetMember("playTime", playTime);
    }
    else if (strchr(pPlayTime, '.'))
    {
        Scaleform::GFx::Value playTime(pPlayTime);
        arPanelObj.SetMember("playTime", playTime);
    }
    else if (strlen(pPlayTime) == 6)
    {
        char day[10] = {};
        char min[10] = {};
        char sec[10] = {};
        strncpy_s(day, 3, pPlayTime, 2);
        strncpy_s(min, 3, pPlayTime + 2, 2);
        strncpy_s(sec, 3, pPlayTime + 4, 2);
        char* end;
        char buffer[260];
        BSsprintf(buffer, sizeof(buffer), "%u%s.%u%s.%u%s.%u%s.%u%s.%u%s",
                  (unsigned int)Parse(day, &end, 10), GetStr(sMenuDispalyDayAbbreviation),
                  (unsigned int)Parse(min, &end, 10), GetStr(sMenuDispalyHourAbbreviation),
                  (unsigned int)Parse(sec, &end, 10), GetStr(sMenuDispalyMinuteAbbreviation),
                  (unsigned int)Parse(day, &end, 10), GetStr(sMenuDispalyDays),
                  (unsigned int)Parse(min, &end, 10), GetStr(sMenuDispalyHours),
                  (unsigned int)Parse(sec, &end, 10), GetStr(sMenuDispalyMinutes));
        Scaleform::GFx::Value playTime(buffer);
        arPanelObj.SetMember("playTime", playTime);
    }
    else
    {
        Scaleform::GFx::Value playTime("-d -h -m");
        arPanelObj.SetMember("playTime", playTime);
    }
}

}
}   // namespace ns_SetPlayTime

// @f4 0x1412bd5a0  game/interface/UISaveLoadManager.cpp:590
namespace ns_UISaveLoadManager_lambda_1f2d4251_operator_call {
namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            class ObjectInterface;
            enum ValueType
            {
                VT_Number = 5,
                VT_String = 6,
                VT_DisplayObject = 10,
                VTC_ManagedBit = 0x40
            };

            union ValueUnion
            {
                double NValue;
                const char* pString;
                void* pData;
            };

            class ObjectInterface
            {
            public:
                bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
                bool PushBack(void* pdata, const Value& value);
                void ObjectRelease(Value* pval, void* pdata);
            };

            ObjectInterface* pObjectInterface;
            ValueType Type;
            ValueUnion mValue;


            Value() : pObjectInterface(0), Type((ValueType)0) {}
            Value(const char* ps) : pObjectInterface(0), Type(VT_String) { mValue.pString = ps; }
            Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
            void SetString(const char* ps) { pObjectInterface = 0; Type = VT_String; mValue.pString = ps; }
            void SetNumber(double v) { pObjectInterface = 0; Type = VT_Number; mValue.NValue = v; }


            ~Value()
            {
                if (IsManagedValue())
                    ObjectRelease();
            }

            bool IsManagedValue() const { return ((Type & VTC_ManagedBit) != 0); }
            bool IsDisplayObject() const { return (Type & 0x8f) == VT_DisplayObject; }
            void ObjectRelease() { pObjectInterface->ObjectRelease(this, mValue.pData); }

            bool SetMember(const char* name, const Value& val)
            {
                return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
            }

            bool PushBack(const Value& val)
            {
                return pObjectInterface->PushBack(mValue.pData, val);
            }
        };
    }
}

using Scaleform::GFx::Value;

extern const char str_id[];
extern const char str_text[];

struct CharacterID
{
    double id;
};

void Scaleform_GFx_Movie_CreateObject(void* pMovie, Value* pValue, const char* pClassName, const Value* pArgs, unsigned int numArgs);

struct SaveLoadLambda
{
    void* pMovie;
    Value* pObject;
    double* pID;
    Value* pArray;

    // src: PC_PDB_2019 0x1412bd5a0
    int UISaveLoadManager_lambda_1f2d4251_operator_call(CharacterID aID, const BSFixedString& arName) const;
};

int SaveLoadLambda::UISaveLoadManager_lambda_1f2d4251_operator_call(CharacterID aID, const BSFixedString& arName) const
{
    if (arName.QLength())
    {

        Scaleform_GFx_Movie_CreateObject(pMovie, pObject, 0, 0, 0);
        pObject->SetMember(str_text, Value(arName.QString()));
        double id = aID.id;
        *pID = id;
        pObject->SetMember(str_id, Value(id));
        pArray->PushBack(*pObject);

    }
    return BSContainer::Continue;
}
}   // namespace ns_UISaveLoadManager_lambda_1f2d4251_operator_call

// @f4 0x142ad1420  game/interface/UISaveLoadManager.cpp:43
namespace ns_init_uUISaveBatchLoadInterval {
// src: PC_PDB_2019 0x142ad1420: uUISaveBatchLoadInterval. One definition, two functions: its dynamic initializer 0x142ad1420 and its atexit
// destructor 0x142bf68f0.
SettingT<INISettingCollection> uUISaveBatchLoadInterval("uUISaveBatchLoadInterval:Menu", 125u);
}   // namespace ns_init_uUISaveBatchLoadInterval

// @f4 0x142bf68f0
// src: PC_PDB_2019 0x142ad1420: uUISaveBatchLoadInterval. One definition, two functions: its dynamic initializer 0x142ad1420 and its atexit
// destructor 0x142bf68f0.
SettingT<INISettingCollection> uUISaveBatchLoadInterval("uUISaveBatchLoadInterval:Menu", 125u);
