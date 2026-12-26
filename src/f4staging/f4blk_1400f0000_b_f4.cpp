// src/f4staging/f4blk_1400f0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <string.h>

// @f4 0x1400fb360
namespace f4m_1400fb360 {
// Switches the thread's memory context for the lifetime of the object.
struct MemoryContextTracker
{
    explicit MemoryContextTracker(uint32_t auiContext) : uiSavedContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextTracker() { DAT_146a8c9c0 = uiSavedContext; }

    uint32_t uiSavedContext;
};

namespace InterfaceStrings
{
const BSFixedString& QLoadingMenu();
const BSFixedString& QMainMenu();
const BSFixedString& QFaderMenu();
const BSFixedString& QPauseMenu();
} // namespace InterfaceStrings

// src: PC_PDB_2019 (UI_MESSAGE_TYPE)
enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_SHOW = 1,
    UI_MESSAGE_HIDE = 3,
    UI_MESSAGE_FORCE_HIDE = 10
};

// src: PC_PDB_2019 (UIMessageQueue)
class UIMessageQueue
{
public:
    static UIMessageQueue* GetSingleton();
    void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType);
    bool HasMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType) const;
};

// src: PC_PDB_2019 (UI)
class UI
{
public:
    static UI* GetSingleton();
    bool GetMenuOpen(const BSFixedString& arMenu);
    void ProcessMessages();
};

// src: PC_PDB_2019 (MenuControls)
class MenuControls
{
public:
    void ForcePauseGame();
};

// src: PC_PDB_2019 (MessageMenuManager)
class MessageMenuManager
{
public:
    void ShowMessages();
};

// src: PC_PDB_2019 (PipboyDataManager)
class PipboyDataManager
{
public:
    void Clear();
};

extern UIMessageQueue* DAT_1458d0ac8;
extern UI* DAT_1458d0898;
extern MenuControls* DAT_1458d0ad8;
extern MessageMenuManager* DAT_1458d0ae8;
extern PipboyDataManager* DAT_1458d0af0;

inline UIMessageQueue* UIMessageQueue::GetSingleton()
{
    return DAT_1458d0ac8;
}

inline UI* UI::GetSingleton()
{
    return DAT_1458d0898;
}

class IFadeDoneCallback;

namespace SendUIMessage
{
void ShowFaderMenu(bool abFadeIn, bool abFadeOut, float afFadeDuration, bool abBlackScreen, float afMinDuration, IFadeDoneCallback* apCallback, bool abAutoClose, unsigned int auiID);
} // namespace SendUIMessage

namespace nsPipboyMenu
{
void ResetPipboyState(bool abFull);
} // namespace nsPipboyMenu

namespace JobListManager
{
void SetLoading(bool abLoading);
} // namespace JobListManager

// src: PC_PDB_2019 (BSSystemUtility)
class BSSystemUtility
{
public:
    static BSSystemUtility& QInstance();
    void FUN_14292c6c0();
    bool GetUserSignedIn() const;

    char pad00[0xbc];
    bool bLostFocus;
    char pad0BD[0x27];
    bool UserEngaged;
};

// src: PC_PDB_2019 (BSSaveDataSystemUtility)
class BSSaveDataSystemUtility
{
public:
    static BSSaveDataSystemUtility& QInstance();
    bool ValidateUser();
};

template <class Event> class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

namespace LoadingStatusChanged
{
struct Event
{
    bool bLoading;
};

BSTEventSource<Event>& QEventSource();
} // namespace LoadingStatusChanged

class TESWorldSpace;

// src: PC_PDB_2019 (BGSTerrainManager)
class BGSTerrainManager
{
public:
    enum UPDATE_TYPE
    {
        UPDATE_NONE,
        UPDATE_NORMAL,
        UPDATE_FORCE
    };

    bool QPendingLoads() const;
    void FinishAllLoads();
    void Update(const NiPoint3& arPosition, const UPDATE_TYPE& areType, bool abForce);
};

// src: PC_PDB_2019 (TESWorldSpace)
class TESWorldSpace
{
public:
    BGSTerrainManager* GetTerrainManager(bool abCreate);
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    TESWorldSpace* GetInteriorLODWorldSpace() const;
};

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    static void SkipVisibleDistantFadeForLoadedCells();

    char pad00[0x48];
    ExtraDataList* spExtraList;
};

// src: PC_PDB_2019 (NiPoint3A)
__declspec(align(16)) class NiPoint3A : public NiPoint3
{
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    char pad00[0xd0];
    NiPoint3A Location;
};

extern TESObjectREFR* DAT_145aa4388;

class BGSLocation;

// src: PC_PDB_2019 (TES)
class TES
{
public:
    void HideLoadingMenu(BGSLocation* apLoadLocation, bool aSkipAutoFadeUp, float afFadeDuration, bool aForceCloseFader);

    char pad00[0x58];
    TESObjectCELL* pInteriorCell;
    char pad60[0x65];
    bool bRunningCellTests;
    bool bRunningCellTests2;
    char padC7[0x11];
    TESWorldSpace* pWorldSpace;
};

extern TES* DAT_145aa4288;

extern SettingT<INISettingCollection> sStartingCell;
extern SettingT<INISettingCollection> sStartingWorld;
extern SettingT<INISettingCollection> sStartingCellX;
extern SettingT<INISettingCollection> sStartingCellY;
extern SettingT<INISettingCollection> sStartingConsoleCommand;
extern SettingT<INISettingCollection> fFadeToBlackFadeSeconds;
extern SettingT<INISettingCollection> fMinSecondsForLoadFadeIn;
extern Setting DAT_14378e628;

// TES::bFirstLoad.
extern bool DAT_1436d4fc0;
extern bool DAT_145a54482;
extern bool DAT_145adbfa4;
extern bool DAT_145adbfa5;
extern bool DAT_1458d08b3;
extern bool DAT_1465422a1;

// src: PC_PDB_2019 0x1400fb360
void TES::HideLoadingMenu(BGSLocation* apLoadLocation, bool aSkipAutoFadeUp, float afFadeDuration, bool aForceCloseFader)
{
    TES* pTES = DAT_145aa4288;
    if (pTES && pTES->pWorldSpace && (!pTES->pInteriorCell || pTES->pInteriorCell->spExtraList->GetInteriorLODWorldSpace()) && apLoadLocation)
    {
        BGSTerrainManager* pTerrainManager = DAT_145aa4288->pWorldSpace->GetTerrainManager(false);
        if (pTerrainManager->QPendingLoads())
            pTerrainManager->FinishAllLoads();
        BGSTerrainManager::UPDATE_TYPE eType = BGSTerrainManager::UPDATE_FORCE;
        pTerrainManager->Update(DAT_145aa4388->Location, eType, false);
    }
    if (DAT_145aa4288 && !DAT_145aa4288->bRunningCellTests && !DAT_145aa4288->bRunningCellTests2)
        TESObjectCELL::SkipVisibleDistantFadeForLoadedCells();

    DAT_145a54482 = false;
    MemoryContextTracker kTracker(0x42);
    JobListManager::SetLoading(false);
    UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QLoadingMenu(), UI_MESSAGE_HIDE);

    if (DAT_145aa4288)
    {
        if (!DAT_145aa4288->bRunningCellTests && !DAT_145aa4288->bRunningCellTests2)
        {
            if (!UI::GetSingleton()->GetMenuOpen(InterfaceStrings::QMainMenu()) && !UIMessageQueue::GetSingleton()->HasMessage(InterfaceStrings::QMainMenu(), UI_MESSAGE_SHOW))
            {
                bool bFullReset = DAT_145adbfa4;
                if (!bFullReset)
                {
                    if (DAT_145adbfa5)
                    {
                        DAT_145adbfa5 = false;
                        nsPipboyMenu::ResetPipboyState(false);
                    }
                    else if (DAT_1436d4fc0 &&
                             ((sStartingCell.uValue.str && *sStartingCell.uValue.str) ||
                              (sStartingWorld.uValue.str && *sStartingWorld.uValue.str && sStartingCellX.uValue.str && *sStartingCellX.uValue.str &&
                               sStartingCellY.uValue.str && *sStartingCellY.uValue.str) ||
                              strlen(sStartingConsoleCommand.uValue.str) > 0))
                    {
                        nsPipboyMenu::ResetPipboyState(false);
                    }
                    if (aForceCloseFader)
                    {
                        UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QFaderMenu(), UI_MESSAGE_HIDE);
                    }
                    else if (!aSkipAutoFadeUp)
                    {
                        SendUIMessage::ShowFaderMenu(false, true, afFadeDuration >= 0.0f ? afFadeDuration : fFadeToBlackFadeSeconds.uValue.f, false,
                                                     afFadeDuration >= 0.0f ? afFadeDuration : fMinSecondsForLoadFadeIn.uValue.f, 0, true, 0);
                    }
                }
                else
                {
                    DAT_145adbfa4 = false;
                    nsPipboyMenu::ResetPipboyState(bFullReset);
                }
                DAT_1436d4fc0 = false;
            }
            else
            {
                DAT_1458d0af0->Clear();
            }
            UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QMainMenu(), UI_MESSAGE_FORCE_HIDE);
        }
        else if (DAT_145aa4288->bRunningCellTests || DAT_145aa4288->bRunningCellTests2)
        {
            UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QFaderMenu(), UI_MESSAGE_HIDE);
        }
    }

    UI::GetSingleton()->ProcessMessages();
    BSSystemUtility::QInstance().FUN_14292c6c0();
    BSSystemUtility& rSystemUtility = BSSystemUtility::QInstance();
    bool bLostFocus = rSystemUtility.bLostFocus;
    bool bNoUser = rSystemUtility.UserEngaged && !rSystemUtility.GetUserSignedIn();
    if ((DAT_14378e628.uValue.b && bLostFocus) || (bNoUser && !bLostFocus))
    {
        if (!UI::GetSingleton()->GetMenuOpen(InterfaceStrings::QPauseMenu()))
            DAT_1458d0ad8->ForcePauseGame();
        if (bNoUser && !bLostFocus)
            BSSaveDataSystemUtility::QInstance().ValidateUser();
    }
    DAT_1458d0ae8->ShowMessages();
    DAT_1458d08b3 = false;
    DAT_1465422a1 = false;
    LoadingStatusChanged::Event kEvent = {false};
    LoadingStatusChanged::QEventSource().Notify(kEvent);
}
}   // namespace f4m_1400fb360
